/* Copyright (c) 2021 OceanBase and/or its affiliates. All rights reserved.
miniob is licensed under the Mulan PSL v2. */
#pragma once

#include <cmath>
#include <cstring>
#include <limits>
#include "common/lang/sstream.h"
#include "common/type/data_type.h"
#include "common/value.h"

class VectorType : public DataType
{
public:
  VectorType() : DataType(AttrType::VECTORS) {}
  int compare(const Value &left, const Value &right) const override
  {
    if (left.attr_type() != AttrType::VECTORS || right.attr_type() != AttrType::VECTORS) return INT32_MAX;
    if (left.length() != right.length()) return 1;
    const float *lhs = left.get_vector();
    const float *rhs = right.get_vector();
    for (int i = 0; i < left.vector_size(); ++i) {
      if (lhs[i] != rhs[i]) return 1;
    }
    return 0;
  }
  RC add(const Value &, const Value &, Value &) const override { return RC::UNIMPLEMENTED; }
  RC subtract(const Value &, const Value &, Value &) const override { return RC::UNIMPLEMENTED; }
  RC multiply(const Value &, const Value &, Value &) const override { return RC::UNIMPLEMENTED; }
  RC to_string(const Value &val, string &result) const override
  {
    if (val.attr_type() != AttrType::VECTORS || val.length() <= 0 || val.length() % sizeof(float) != 0) return RC::INVALID_ARGUMENT;
    stringstream ss;
    ss.precision(std::numeric_limits<float>::max_digits10);
    ss << "[";
    const float *v = val.get_vector();
    for (int i = 0; i < val.vector_size(); ++i) { if (i) ss << ", "; ss << v[i]; }
    ss << "]";
    result = ss.str();
    return result.size() <= 262128 ? RC::SUCCESS : RC::INVALID_ARGUMENT;
  }
};
