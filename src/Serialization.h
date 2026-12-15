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
void WriteAsBytes<simd::float2>(std::ostream& out, const simd::float2& value) {
  WriteAsBytes(out, value.x);
  WriteAsBytes(out, value.y);
}

template <>
void WriteAsBytes<simd::float3>(std::ostream& out, const simd::float3& value) {
  WriteAsBytes(out, value.x);
  WriteAsBytes(out, value.y);
  WriteAsBytes(out, value.z);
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

template <typename T>
static void WriteField(std::ostream& out, std::string_view field, const T& value) {
  out << field << ";";
  WriteAsBytes(out, value);
}

// returns whether success
template <typename T>
[[nodiscard]] static bool ReadFromBytes(std::istream& in, T& value) {
  in.read(reinterpret_cast<char*>(&value), sizeof(T));
  return static_cast<bool>(in);
}

// returns whether success
template <>
bool ReadFromBytes(std::istream& in, simd::float2& value) {
  float x, y;
  if (!ReadFromBytes(in, x) || !ReadFromBytes(in, y)) {
    return false;
  }
  value = simd::make_float2(x, y);
  return true;
}

// returns whether success
template <>
bool ReadFromBytes(std::istream& in, simd::float3& value) {
  float x, y, z;
  if (!ReadFromBytes(in, x) || !ReadFromBytes(in, y) || !ReadFromBytes(in, z)) {
    return false;
  }
  value = simd::make_float3(x, y, z);
  return true;
}

// returns whether success
template <typename T>
static bool ReadFromBytes(std::istream& in, std::vector<T>& value) {
  value.clear();

  // first read the size of the vector
  std::size_t size;
  if (!ReadFromBytes(in, size)) {
    return false;
  }

  value.reserve(size);
  for (std::size_t i = 0; i < size; ++i) {
    T v;
    if (!ReadFromBytes(in, v)) {
      return false;
    }
    value.emplace_back(std::move(v));
  }

  return static_cast<bool>(in);
}

// returns whether success
template <typename T>
static bool ReadField(std::istream& in, std::string_view field, T& value) {
  std::string actual;
  std::getline(in, actual, ';');
  if (actual != field) {
    return false;
  }
  return ReadFromBytes(in, value);
}
}  // namespace app

#endif  // SERIALIZATION_H
