#ifndef SERIALIZATION_H
#define SERIALIZATION_H

#include <simd/simd.h>

#include <iostream>

namespace app {
template <typename T>
static void WriteAsBytes(std::ostream& out, const T& value) {
  out.write(reinterpret_cast<const char*>(&value), sizeof(T));
}

template <>
void WriteAsBytes<simd::float3>(std::ostream& out, const simd::float3& value) {
  WriteAsBytes<float>(out, value.x);
  WriteAsBytes<float>(out, value.y);
  WriteAsBytes<float>(out, value.z);
}

template <typename T>
static void WriteAsBytes(std::ostream& out, const std::vector<T>& value) {
  // first write the size of the vector
  WriteAsBytes(out, value.size());

  // then write the individual elements
  for (const T& v : value) {
    WriteAsBytes(out, v);
  }
}
}  // namespace app

#endif  // SERIALIZATION_H
