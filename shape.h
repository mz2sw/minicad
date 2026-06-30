#ifndef SHAPE_H
#define SHAPE_H
#include <string>
#include <vector>
#include <QPainter>

struct Point2D{
    double x = 0.0;
    double y = 0.0;
};

class Shape
{
public:
    Shape();
    virtual ~Shape() = default;
    virtual void draw(QPainter& painter) const = 0;//绘图函数
    virtual std::string getType() const = 0;//返回类型 比如LINE等
    virtual std::string serialize() const = 0;//打印控制点
    virtual std::vector<std::pair<std::string, std::string>> getProperties() const = 0;//吐出属性对
};

#endif // SHAPE_H
