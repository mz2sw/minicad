#include "arc.h"
#include <cmath>
#include <QDebug>

Arc::Arc(Point2D p1, Point2D p2, Point2D p3)
    : p1_(p1), p2_(p2), p3_(p3)
{
    calculateArcData(); //立即触发计算
}

std::string Arc::getType() const {
    return "ARC";
}

std::string Arc::serialize() const {
    return "ARC," + std::to_string(p1_.x) + "," + std::to_string(p1_.y) + ","
           + std::to_string(p2_.x) + "," + std::to_string(p2_.y) + ","
           + std::to_string(p3_.x) + "," + std::to_string(p3_.y);
}

std::vector<std::pair<std::string, std::string>> Arc::getProperties() const {
    // L = R * Δθ
    double diff = end_angle_ - start_angle_;
    if (diff < 0) diff += 360.0; // 确保是逆时针正角度差
    double arc_length = radius_ * (diff * 3.14159265358979323846 / 180.0);

    return {
        {"图元类型", getType()},
        {"圆心坐标", "(" + std::to_string(center_.x) + ", " + std::to_string(center_.y) + ")"},
        {"半径大小", std::to_string(radius_)},
        {"起始角度", std::to_string(start_angle_) + "°"},
        {"结束角度", std::to_string(end_angle_) + "°"},
        {"圆弧弧长", std::to_string(arc_length)}
    };
}

void Arc::calculateArcData() {
    double x1 = p1_.x, y1 = p1_.y;
    double x2 = p2_.x, y2 = p2_.y;
    double x3 = p3_.x, y3 = p3_.y;
    double D = 2 * (x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2));
    if (std::abs(D) < 1e-6) {
        center_ = {0.0, 0.0}; radius_ = 0.0; return;
    }
    double r1 = x1*x1 + y1*y1; double r2 = x2*x2 + y2*y2; double r3 = x3*x3 + y3*y3;
    center_.x = (r1 * (y2 - y3) + r2 * (y3 - y1) + r3 * (y1 - y2)) / D;
    center_.y = (x1 * (r2 - r3) + x2 * (r3 - r1) + x3 * (r1 - r2)) / D;
    radius_ = std::sqrt(std::pow(x1 - center_.x, 2) + std::pow(y1 - center_.y, 2));

    double s_rad = std::atan2(-(y1 - center_.y), x1 - center_.x);
    double m_rad = std::atan2(-(y2 - center_.y), x2 - center_.x);
    double e_rad = std::atan2(-(y3 - center_.y), x3 - center_.x);

    start_angle_ = s_rad * 180.0 / 3.141592653589793;
    double mid_angle = m_rad * 180.0 / 3.141592653589793;
    end_angle_ = e_rad * 180.0 / 3.141592653589793;

    if (start_angle_ < 0) start_angle_ += 360.0;
    if (mid_angle < 0) mid_angle += 360.0;
    if (end_angle_ < 0) end_angle_ += 360.0;

    double diff = mid_angle - start_angle_;
    if (diff < 0) diff += 360.0;
}

void Arc::draw(QPainter& painter) const
{
    if (radius_ < 1e-6) return;
    painter.setPen(QPen(Qt::blue, 2));
    double rect_x = center_.x - radius_;
    double rect_y = center_.y - radius_;
    double rect_width = radius_ * 2;
    double rect_height = radius_ * 2;
    double span_angle = end_angle_ - start_angle_;
    if (span_angle < 0) span_angle += 360.0;

    // 同样取负号修正
    double m_rad = std::atan2(-(p2_.y - center_.y), p2_.x - center_.x);
    double mid_angle = m_rad * 180.0 / 3.141592653589793;
    if (mid_angle < 0) mid_angle += 360.0;

    double mid_diff = mid_angle - start_angle_;
    if (mid_diff < 0) mid_diff += 360.0;
    if (mid_diff > span_angle)
    {
        span_angle = span_angle - 360.0;
    }
    int qt_start = static_cast<int>(start_angle_ * 16);
    int qt_span = static_cast<int>(span_angle * 16);
    painter.drawArc(rect_x, rect_y, rect_width, rect_height, qt_start, qt_span);
}