// JSON mínimo y sin dependencias para los mensajes del motor (mismo formato que la web). Lectura rápida, sin excepciones.
#pragma once
#include <string>
#include <vector>
#include <memory>
#include <cstdlib>
#include <cstring>
#include <cmath>
namespace mg {
struct Json {
  enum Type { Null, Bool, Num, Str, Arr, Obj } type = Null;
  double num = 0; bool b = false; std::string str;
  std::vector<Json> arr; std::vector<std::pair<std::string, Json>> obj;
  bool isNull() const { return type == Null; }
  bool isNum() const { return type == Num || type == Bool; }
  bool isArr() const { return type == Arr; }
  bool isObj() const { return type == Obj; }
  bool isStr() const { return type == Str; }
  double d(double def = 0) const { return type == Num ? num : type == Bool ? (b ? 1 : 0) : def; }
  int i(int def = 0) const { return type == Num ? (int) num : type == Bool ? (b ? 1 : 0) : def; }
  size_t size() const { return type == Arr ? arr.size() : type == Obj ? obj.size() : 0; }
  const Json& operator[] (size_t k) const { static const Json nul; return type == Arr && k < arr.size() ? arr[k] : nul; }
  const Json& operator[] (const char* k) const { static const Json nul; if (type == Obj) for (auto& p : obj) if (p.first == k) return p.second; return nul; }
  const Json& operator[] (int k) const { return (*this)[(size_t) (k < 0 ? 0x7fffffff : k)]; }
  bool truthy() const { return type == Num ? (num != 0 && num == num) : type == Bool ? b : type == Str ? ! str.empty() : (type == Arr || type == Obj); }
  bool has(const char* k) const { if (type == Obj) for (auto& p : obj) if (p.first == k) return true; return false; }
  std::vector<double> nums() const { std::vector<double> o; if (type == Arr) { o.reserve(arr.size()); for (auto& x : arr) o.push_back(x.d()); } return o; }
  std::vector<float> floats() const { std::vector<float> o; if (type == Arr) { o.reserve(arr.size()); for (auto& x : arr) o.push_back((float) x.d()); } return o; }

  static Json parse(const char* s, size_t n) { size_t p = 0; Json j; parseVal(s, n, p, j); return j; }
  static Json parse(const std::string& s) { return parse(s.data(), s.size()); }
private:
  static void ws(const char* s, size_t n, size_t& p) { while (p < n && (s[p] == ' ' || s[p] == '\n' || s[p] == '\r' || s[p] == '\t')) p++; }
  static void parseStr(const char* s, size_t n, size_t& p, std::string& out) {
    p++; out.clear();
    while (p < n && s[p] != '"') {
      char c = s[p++];
      if (c == '\\' && p < n) { char e = s[p++];
        switch (e) { case 'n': out += '\n'; break; case 't': out += '\t'; break; case 'r': out += '\r'; break; case 'b': out += '\b'; break; case 'f': out += '\f'; break;
          case 'u': { unsigned cp = 0; for (int k = 0; k < 4 && p < n; k++) { char h = s[p++]; cp = cp * 16 + (unsigned) (h >= 'a' ? h - 'a' + 10 : h >= 'A' ? h - 'A' + 10 : h - '0'); }
            if (cp >= 0xD800 && cp < 0xDC00 && p + 6 <= n && s[p] == '\\' && s[p + 1] == 'u') { unsigned lo = 0; p += 2; for (int k = 0; k < 4; k++) { char h = s[p++]; lo = lo * 16 + (unsigned) (h >= 'a' ? h - 'a' + 10 : h >= 'A' ? h - 'A' + 10 : h - '0'); } cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00); }
            if (cp < 0x80) out += (char) cp; else if (cp < 0x800) { out += (char) (0xC0 | (cp >> 6)); out += (char) (0x80 | (cp & 63)); }
            else if (cp < 0x10000) { out += (char) (0xE0 | (cp >> 12)); out += (char) (0x80 | ((cp >> 6) & 63)); out += (char) (0x80 | (cp & 63)); }
            else { out += (char) (0xF0 | (cp >> 18)); out += (char) (0x80 | ((cp >> 12) & 63)); out += (char) (0x80 | ((cp >> 6) & 63)); out += (char) (0x80 | (cp & 63)); } break; }
          default: out += e; } }
      else out += c;
    }
    p++;
  }
  static void parseVal(const char* s, size_t n, size_t& p, Json& j) {
    ws(s, n, p); if (p >= n) return; const char c = s[p];
    if (c == '{') { j.type = Obj; p++; ws(s, n, p); if (p < n && s[p] == '}') { p++; return; }
      while (p < n) { ws(s, n, p); if (p >= n || s[p] != '"') break; std::string k; parseStr(s, n, p, k); ws(s, n, p); if (p < n && s[p] == ':') p++; j.obj.emplace_back(std::move(k), Json()); parseVal(s, n, p, j.obj.back().second); ws(s, n, p); if (p < n && s[p] == ',') { p++; continue; } if (p < n && s[p] == '}') p++; break; } }
    else if (c == '[') { j.type = Arr; p++; ws(s, n, p); if (p < n && s[p] == ']') { p++; return; }
      while (p < n) { j.arr.emplace_back(); parseVal(s, n, p, j.arr.back()); ws(s, n, p); if (p < n && s[p] == ',') { p++; continue; } if (p < n && s[p] == ']') p++; break; } }
    else if (c == '"') { j.type = Str; parseStr(s, n, p, j.str); }
    else if (c == 't') { j.type = Bool; j.b = true; p += 4; }
    else if (c == 'f') { j.type = Bool; j.b = false; p += 5; }
    else if (c == 'n') { j.type = Null; p += 4; }
    else { j.type = Num; char* e = nullptr; j.num = std::strtod(s + p, &e); p = e > s + p ? (size_t) (e - s) : p + 1; }
  }
};
}
