#ifndef LINE_H
#define LINE_H

#include "shape.h"
//直线类
class Line : public Shape
{
public:
    Line(Point2D start, Point2D end);
    void draw(QPainter& painter) const override;
    std::string getType() const override;
    std::string serialize() const override;
    std::vector<std::pair<std::string, std::string>> getProperties() const override;
    double getLength() const; //直线特有的两个函数 获得长度
    double getAngle() const; //获得角度
private:
    Point2D start_;
    Point2D end_;
};

#endif // LINE_H
