#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "shape.h"
#include <QMainWindow>
#include <QMouseEvent>


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;//捕获鼠标实时路径

private:
    Ui::MainWindow *ui;
    std::vector<Shape*> paper_;
    enum DrawMode {
        MODE_NONE,  // 没选按钮
        MODE_LINE,  // 选中了画直线
        MODE_ARC    // 选中了画圆弧
    };
    DrawMode currentMode_ = MODE_NONE;
    int drawStatus_ = 0;
    Point2D tempStart_;
    Point2D tempMid_;
    Point2D currentMousePos_;
    struct LogEntry {//日志记录
        QString timestamp;
        QString action;
        QString detail;
    };
    std::vector<LogEntry> operationLog_;
    void addLog(const QString& action, const QString& detail);

private slots:
    void onExportTriggered();
    void onExportLogTriggered();
};
#endif // MAINWINDOW_H
