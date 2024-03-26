#pragma once
#include <cmath>
#include <iostream>

class Vector {
 public:
  Vector();
  Vector(int64_t pointx, int64_t pointy);
  ~Vector() = default;

  int64_t GetX() const;
  int64_t GetY() const;
  int64_t operator*(const Vector& other) const;
  int64_t operator^(const Vector& other) const;
  Vector& operator+=(const Vector& other);
  Vector& operator-=(const Vector& other);
  Vector& operator*=(int64_t scalar);
  Vector operator-() const;

 private:
  int64_t x_ = 0;
  int64_t y_ = 0;
};

class Point;
class Segment;

class IShape {
 public:
  IShape() = default;
  virtual ~IShape() = default;
  virtual void Move(const Vector& vec) = 0;
  virtual bool ContainsPoint(const Point& point) const = 0;
  virtual bool CrossSegment(const Segment& segment) const = 0;
  virtual IShape* Clone() const = 0;
};

class Point : public IShape {
 public:
  Point(int64_t point1, int64_t point2);
  ~Point() override = default;

  int64_t GetX() const;
  int64_t GetY() const;
  void Move(const Vector& vec) override;
  bool ContainsPoint(const Point& point) const override;
  bool CrossSegment(const Segment& segment) const override;
  Point* Clone() const override;

 private:
  int64_t x_ = 0;
  int64_t y_ = 0;
};

Vector operator-(const Point& point1, const Point& point2);

class Segment : public IShape {
 public:
  Segment(Point point1, Point point2);
  ~Segment() override = default;

  Point GetA() const;
  Point GetB() const;
  void Move(const Vector& vec) override;
  bool ContainsPoint(const Point& point) const override;
  bool CrossSegment(const Segment& segment) const override;
  Segment* Clone() const override;

 private:
  Point a_;
  Point b_;
};

class Line : public IShape {
 public:
  Line(Point point1, Point point2);
  ~Line() override = default;

  int GetA() const;
  int GetB() const;
  int GetC() const;
  void Move(const Vector& vec) override;
  bool ContainsPoint(const Point& point) const override;
  bool CrossSegment(const Segment& segment) const override;
  Line* Clone() const override;

 private:
  Point a_;
  Point b_;
};

class Ray : public IShape {
 public:
  Ray(Point point1, Point point2);
  ~Ray() override = default;

  Point GetA() const;
  Vector GetVector() const;
  void Move(const Vector& vec) override;
  bool ContainsPoint(const Point& point) const override;
  bool CrossSegment(const Segment& segment) const override;
  Ray* Clone() const override;

 private:
  Point a_;
  Point b_;
};

class Circle : public IShape {
 public:
  Circle(Point point, size_t radius);
  ~Circle() override = default;

  Point GetCentre() const;
  size_t GetRadius() const;
  void Move(const Vector& vec) override;
  bool ContainsPoint(const Point& point) const override;
  bool CrossSegment(const Segment& segment) const override;
  Circle* Clone() const override;

 private:
  Point a_;
  size_t r_;
};
