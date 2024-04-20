#pragma once
#include <cmath>
#include <iostream>

class Vector {
 public:
  Vector() = default;
  Vector(int64_t pointx, int64_t pointy);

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
  virtual ~IShape() = default;
  virtual void Move(const Vector& vec) = 0;
  virtual bool ContainsPoint(const Point& point) const = 0;
  virtual bool CrossSegment(const Segment& segment) const = 0;
  virtual IShape* Clone() const = 0;
};

class Point : public IShape {
 public:
  Point(int64_t point1, int64_t point2);

  int64_t GetX() const;
  int64_t GetY() const;
  void Move(const Vector& vec) override;
  bool ContainsPoint(const Point& point) const override;
  bool CrossSegment(const Segment& segment) const override;
  IShape* Clone() const override;

 private:
  int64_t x_ = 0;
  int64_t y_ = 0;
};

Vector operator-(const Point& point1, const Point& point2);

class Segment : public IShape {
 public:
  Segment(const Point& point1, const Point& point2);

  Point GetA() const;
  Point GetB() const;
  void Move(const Vector& vec) override;
  bool ContainsPoint(const Point& point) const override;
  bool CrossSegment(const Segment& segment) const override;
  IShape* Clone() const override;

 private:
  Point a_;
  Point b_;
};

class Line : public IShape {
 public:
  Line(const Point& point1, const Point& point2);

  int GetA() const;
  int GetB() const;
  int GetC() const;
  void Move(const Vector& vec) override;
  bool ContainsPoint(const Point& point) const override;
  bool CrossSegment(const Segment& segment) const override;
  IShape* Clone() const override;

 private:
  Point a_;
  Point b_;
};

class Ray : public IShape {
 public:
  Ray(const Point& point1, const Point& point2);

  Point GetA() const;
  Vector GetVector() const;
  void Move(const Vector& vec) override;
  bool ContainsPoint(const Point& point) const override;
  bool CrossSegment(const Segment& segment) const override;
  IShape* Clone() const override;

 private:
  Point a_;
  Point b_;
};

class Circle : public IShape {
 public:
  Circle(const Point& point, size_t radius);

  Point GetCentre() const;
  size_t GetRadius() const;
  void Move(const Vector& vec) override;
  bool ContainsPoint(const Point& point) const override;
  bool CrossSegment(const Segment& segment) const override;
  IShape* Clone() const override;

 private:
  Point a_;
  size_t r_;
};
