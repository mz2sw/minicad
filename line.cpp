#include "line.h"
#include <cmath>

Line::Line(Point2D start, Point2D end):start_(start),end_(end)
{

}

double Line::getLength() const
{
    //根据公式：√((x2-x1)² + (y2-y1)²)得到
    return std::sqrt(std::pow(end_.x - start_.x, 2) + std::pow(end_.y - start_.y, 2));
}

double Line::getAngle() const
{
    // 返回值是弧度值：-π 到 π
    double radians = std::atan2(end_.y - start_.y, end_.x - start_.x);

    // 弧度转角度公式：弧度 * 180 / π
    double degrees = radians * 180.0 / 3.14159265358979323846;

    if (degrees < 0) {
        degrees += 360.0;
    }
    return degrees;
}

std::string Line::getType() const
{
    return "LINE";
}

std::string Line::serialize() const
{
    // std::to_string 可以把 double 完美转成字符串
    return "LINE," + std::to_string(start_.x) + "," + std::to_string(start_.y) + ","
           + std::to_string(end_.x) + "," + std::to_string(end_.y);
}

std::vector<std::pair<std::string, std::string>> Line::getProperties() const
{
    std::vector<std::pair<std::string, std::string>> props;

    props.push_back({"图元类型", getType()});
    props.push_back({"起始坐标", "(" + std::to_string(start_.x) + ", " + std::to_string(start_.y) + ")"});
    props.push_back({"结束坐标", "(" + std::to_string(end_.x) + ", " + std::to_string(end_.y) + ")"});
    props.push_back({"直线长度", std::to_string(getLength())});
    props.push_back({"旋转角度", std::to_string(getAngle()) + "°"});

    return props;
}

void Line::draw(QPainter& painter) const
{
    painter.setPen(QPen(Qt::black, 2));
    painter.drawLine(start_.x, start_.y, end_.x, end_.y);

}