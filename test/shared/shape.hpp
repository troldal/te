//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
#pragma once
#include "boost/te.hpp"

#if !defined(_WIN32)
#define SHAPE_API __attribute__((visibility("default")))
#elif defined(BUILD_SHAPE_LIBRARY)
#define SHAPE_API __declspec(dllexport)
#else
#define SHAPE_API __declspec(dllimport)
#endif

struct Shape {
  double area() const {
    return boost::te::call<double>(
        [](auto const &self) -> double { return self.area(); }, *this);
  }
  void scale(double factor) {
    boost::te::call([](auto &self, double factor) { self.scale(factor); },
                    *this, factor);
  }
};

// Uses the functions in another order than the host
SHAPE_API double scale_and_get_area(boost::te::poly<Shape> &shape);
SHAPE_API boost::te::poly<Shape> copy_shape(boost::te::poly<Shape> const &shape);
SHAPE_API boost::te::poly<Shape> make_shape();
