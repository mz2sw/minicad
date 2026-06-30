#ifndef ARC_H
#define ARC_H

#include "shape.h"
//圆弧类
class Arc : public Shape
{
public:
    //三点确定一个圆（圆弧）:起点、过渡点、终点
    Arc(Point2D p1, Point2D p2, Point2D p3);
    void draw(QPainter& painter) const override;
    std::string getType() const override;
    std::string serialize() const override;
    std::vector<std::pair<std::string, std::string>> getProperties() const override;

    double getArcLength() const;

private:
    Point2D p1_; // 起点
    Point2D p2_; // 过渡点
    Point2D p3_; // 终点

    Point2D center_;      // 圆心
    double radius_ = 0.0; // 半径
    double start_angle_ = 0.0; // 起始角度 圆心右侧直线和该点的角度
    double end_angle_ = 0.0;   // 结束角度

    // 算出上面的圆心和半径
    void calculateArcData();
};

#endif // ARC_H
