#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "line.h"
#include <QDebug>
#include "arc.h"
#include <QActionGroup>
#include <QFileDialog>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QDateTime>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setMouseTracking(true);

    if (this->centralWidget()) {
        this->centralWidget()->setMouseTracking(true);
    }
    //设置互斥
    QActionGroup* modeGroup = new QActionGroup(this);
    modeGroup->addAction(ui->actionDrawLine);
    modeGroup->addAction(ui->actionDrawArc);
    modeGroup->setExclusive(true);

    connect(ui->actionDrawLine, &QAction::triggered, this, [this](bool checked) {
        if (checked) {
            currentMode_ = MODE_LINE; // 切到画线模式
            addLog("模式切换", "切换到画直线模式");
        } else {
            currentMode_ = MODE_NONE;
            addLog("模式切换", "退出画直线模式");
        }
        drawStatus_ = 0;
        this->update();
    });

    connect(ui->actionDrawArc, &QAction::triggered, this, [this](bool checked) {
        if (checked) {
            currentMode_ = MODE_ARC; // 切到画弧模式
            addLog("模式切换", "切换到画弧模式");
        } else {
            currentMode_ = MODE_NONE;
            addLog("模式切换", "退出画弧模式");
        }
        drawStatus_ = 0;
        this->update();
    });

    connect(ui->actionExport, &QAction::triggered, this, &MainWindow::onExportTriggered);
    connect(ui->actionExportlog,&QAction::triggered,this,&MainWindow::onExportLogTriggered);
}

MainWindow::~MainWindow()
{
    for (auto shape : paper_) delete shape;
    delete ui;
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    QMainWindow::paintEvent(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    for (const auto& shape : paper_) {
        shape->draw(painter);
    }

    if (drawStatus_ == 1)
    {
        QPen previewPen(Qt::gray, 1, Qt::DashLine);
        painter.setPen(previewPen);
        painter.drawLine(tempStart_.x, tempStart_.y, currentMousePos_.x, currentMousePos_.y);
    }
    else if (drawStatus_ == 2 && currentMode_ == MODE_ARC)
    {
        // 用起点、过渡点、当前鼠标位置（模拟终点）现算一个圆弧用于预览
        double x1 = tempStart_.x, y1 = tempStart_.y;
        double x2 = tempMid_.x,   y2 = tempMid_.y;
        double x3 = static_cast<double>(currentMousePos_.x);
        double y3 = static_cast<double>(currentMousePos_.y);

        double D = 2 * (x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2));
        if (std::abs(D) > 1e-6) // 三点不共线才能算出圆，否则直接跳过不画
        {
            double r1 = x1*x1 + y1*y1;
            double r2 = x2*x2 + y2*y2;
            double r3 = x3*x3 + y3*y3;

            double cx = (r1 * (y2 - y3) + r2 * (y3 - y1) + r3 * (y1 - y2)) / D;
            double cy = (x1 * (r2 - r3) + x2 * (r3 - r1) + x3 * (r1 - r2)) / D;
            double radius = std::sqrt(std::pow(x1 - cx, 2) + std::pow(y1 - cy, 2));

            double s_rad = std::atan2(-(y1 - cy), x1 - cx);
            double m_rad = std::atan2(-(y2 - cy), x2 - cx);
            double e_rad = std::atan2(-(y3 - cy), x3 - cx);

            double start_angle = s_rad * 180.0 / 3.141592653589793;
            double mid_angle   = m_rad * 180.0 / 3.141592653589793;
            double end_angle   = e_rad * 180.0 / 3.141592653589793;

            if (start_angle < 0) start_angle += 360.0;
            if (mid_angle   < 0) mid_angle   += 360.0;
            if (end_angle   < 0) end_angle   += 360.0;

            double span_angle = end_angle - start_angle;
            if (span_angle < 0) span_angle += 360.0;

            double mid_diff = mid_angle - start_angle;
            if (mid_diff < 0) mid_diff += 360.0;
            if (mid_diff > span_angle)
            {
                span_angle -= 360.0;
            }

            QPen previewPen(Qt::gray, 1, Qt::DashLine);
            painter.setPen(previewPen);

            double rect_x = cx - radius;
            double rect_y = cy - radius;
            double rect_w = radius * 2;
            double rect_h = radius * 2;
            int qt_start = static_cast<int>(start_angle * 16);
            int qt_span  = static_cast<int>(span_angle * 16);

            painter.drawArc(rect_x, rect_y, rect_w, rect_h, qt_start, qt_span);
        }
    }
}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::RightButton)
    {
        if (drawStatus_ > 0) {
            QString modeStr = (currentMode_ == MODE_LINE) ? "直线" : "弧";
            addLog("取消操作", QString("取消了正在绘制的%1 (drawStatus=%2)").arg(modeStr).arg(drawStatus_));
            drawStatus_ = 0;
            this->update();
        }
        return;
    }

    if (event->button() == Qt::LeftButton)
    {
        if (currentMode_ == MODE_NONE) return;
        // 画直线
        if (currentMode_ == MODE_LINE)
        {
            if (drawStatus_ == 0) {
                tempStart_.x = event->pos().x();
                tempStart_.y = event->pos().y();
                drawStatus_ = 1; // 抓完起点，等待终点
                addLog("绘图-起点", QString("直线起点 (%1, %2)").arg(tempStart_.x).arg(tempStart_.y));
            }
            else if (drawStatus_ == 1) {
                Point2D tempEnd = {static_cast<double>(event->pos().x()), static_cast<double>(event->pos().y())};
                paper_.push_back(new Line(tempStart_, tempEnd));
                addLog("绘图-终点", QString("直线终点 (%1, %2)，图形已生成").arg(tempEnd.x).arg(tempEnd.y));
                drawStatus_ = 0; // 完工清零
                this->update();
            }
        }
        else if (currentMode_ == MODE_ARC)
        {
            if (drawStatus_ == 0) {
                tempStart_.x = event->pos().x();
                tempStart_.y = event->pos().y();
                drawStatus_ = 1; // 抓完起点，等待过渡点
                addLog("绘图-起点", QString("弧起点 (%1, %2)").arg(tempStart_.x).arg(tempStart_.y));
            }
            else if (drawStatus_ == 1) {
                tempMid_.x = event->pos().x();
                tempMid_.y = event->pos().y();
                drawStatus_ = 2; // 抓完过渡点，等待终点
                addLog("绘图-过渡点", QString("弧过渡点 (%1, %2)").arg(tempMid_.x).arg(tempMid_.y));
            }
            else if (drawStatus_ == 2) {
                Point2D tempEnd = {static_cast<double>(event->pos().x()), static_cast<double>(event->pos().y())};
                paper_.push_back(new Arc(tempStart_, tempMid_, tempEnd));
                addLog("绘图-终点", QString("弧终点 (%1, %2)，图形已生成").arg(tempEnd.x).arg(tempEnd.y));
                drawStatus_ = 0; // 完工清零
                this->update();
            }
        }
    }
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    // 起点确定后
    if (drawStatus_ == 1 || drawStatus_ == 2)
    {
        // 跟踪当前鼠标位置
        currentMousePos_.x = event->pos().x();
        currentMousePos_.y = event->pos().y();
        // 一直刷新
        this->update();
    }
}

void MainWindow::onExportTriggered()
{
    //首先弹出文件保存对话框
    QString fileName = QFileDialog::getSaveFileName(
        this,
        tr("导出画布内容"),
        QString(),
        tr("文本文件 (*.txt)"));//结束后返回文件完整路径

    if (fileName.isEmpty()) {
        return;
    }

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("导出失败"), tr("无法打开文件进行写入"));
        return;
    }
    //开始写
    QTextStream out(&file);

    for (size_t i = 0; i < paper_.size(); ++i) {
        Shape* shape = paper_[i];
        out << "Shape " << i << ":\n";

        auto props = shape->getProperties();
        for (const auto& kv : props) {
            out << "  " << QString::fromStdString(kv.first)
            << " = " << QString::fromStdString(kv.second) << "\n";
        }
        out << "\n";
    }
    file.close();
    addLog("导出", QString("导出画布内容到 %1（共%2个图形）").arg(fileName).arg(paper_.size()));
}

void MainWindow::addLog(const QString& action, const QString& detail)
{
    LogEntry entry;
    entry.timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    entry.action = action;
    entry.detail = detail;
    operationLog_.push_back(entry);
}

void MainWindow::onExportLogTriggered()
{
    QString fileName = QFileDialog::getSaveFileName(
        this,
        tr("导出操作日志"),
        QString(),
        tr("文本文件 (*.txt)"));
    if (fileName.isEmpty()) {
        return;
    }

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("导出失败"), tr("无法打开文件进行写入"));
        return;
    }

    QTextStream out(&file);

    for (const auto& entry : operationLog_) {
        out << entry.timestamp << "  [" << entry.action << "]  " << entry.detail << "\n";
    }

    file.close();
    addLog("导出日志", QString("导出操作日志到 %1").arg(fileName));
}
