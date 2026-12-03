#include <anypay/events.hpp>

#include <cstddef>

namespace anypay {
namespace {

bool is_lower(char c) noexcept { return c >= 'a' && c <= 'z'; }
bool is_digit(char c) noexcept { return c >= '0' && c <= '9'; }

// [a-z][a-z0-9]*
bool is_name_segment(std::string_view s) noexcept {
  if (s.empty() || !is_lower(s.front())) return false;
  for (char c : s) {
    if (!is_lower(c) && !is_digit(c)) return false;
  }
  return true;
}

// v[1-9][0-9]*
bool is_version_segment(std::string_view s) noexcept {
  if (s.size() < 2 || s[0] != 'v' || s[1] < '1' || s[1] > '9') return false;
  for (std::size_t i = 2; i < s.size(); ++i) {
    if (!is_digit(s[i])) return false;
  }
  return true;
}

}  // namespace

bool is_event_type(std::string_view type) noexcept {
  if (type.substr(0, event_type_prefix.size()) != event_type_prefix) return false;
  std::string_view rest = type.substr(event_type_prefix.size());

  std::size_t segments = 0;
  while (true) {
    const std::size_t dot = rest.find('.');
    const std::string_view segment = rest.substr(0, dot);
    if (dot == std::string_view::npos) {
      // Last segment is the version; it needs at least <resource>.<action> before it.
      return segments >= 2 && is_version_segment(segment);
    }
    if (!is_name_segment(segment)) return false;
    ++segments;
    rest.remove_prefix(dot + 1);
  }
}

}  // namespace anypay
