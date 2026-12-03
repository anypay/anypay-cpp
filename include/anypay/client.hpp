#pragma once

#include <iosfwd>
#include <string>

namespace anypay {

/// The production API.
inline constexpr const char* default_base_url = "https://api.anypayx.com";

/// Settings for a `Client`. Streaming it with `operator<<` is safe to log: the access token is redacted.
struct Options {
  /// The merchant access token; empty means none.
  std::string access_token;
  /// Where requests go.
  std::string base_url = default_base_url;
  /// The `User-Agent` header sent with every request.
  std::string user_agent = default_user_agent();

  /// `anypay-cpp/<version>`.
  [[nodiscard]] static std::string default_user_agent();
};

/// Writes `options` with the access token redacted.
std::ostream& operator<<(std::ostream& os, const Options& options);

/// Returns `options` as a string with the access token redacted.
[[nodiscard]] std::string to_string(const Options& options);

/// The Anypay API client.
///
/// This is a placeholder: it holds configuration only. Operations (invoices, payment requests,
/// accounts, webhooks, events) will be generated from anypay-spec.
class Client {
 public:
  Client() = default;
  explicit Client(Options options);

  [[nodiscard]] const Options& options() const noexcept { return options_; }

 private:
  Options options_;
};

}  // namespace anypay
