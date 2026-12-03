#pragma once

#include <string_view>

namespace anypay {

/// The prefix of every Anypay CloudEvents `type`.
inline constexpr std::string_view event_type_prefix = "com.anypayx.";

/// Reports whether `type` is a well-formed Anypay CloudEvents type,
/// `com.anypayx.<resource>.<action>.v<N>`, for example `com.anypayx.invoice.paid.v1`.
/// Same pattern as anypay-spec's event linter, with the com.anypayx namespace.
[[nodiscard]] bool is_event_type(std::string_view type) noexcept;

}  // namespace anypay
