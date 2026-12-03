#include <anypay/client.hpp>
#include <anypay/version.hpp>

#include <ostream>
#include <sstream>
#include <utility>

namespace anypay {

std::string Options::default_user_agent() { return std::string("anypay-cpp/") + version; }

std::ostream& operator<<(std::ostream& os, const Options& options) {
  os << "Options{base_url=" << options.base_url
     << ", access_token=" << (options.access_token.empty() ? "<none>" : "<redacted>")
     << ", user_agent=" << options.user_agent << "}";
  return os;
}

std::string to_string(const Options& options) {
  std::ostringstream os;
  os << options;
  return os.str();
}

Client::Client(Options options) : options_(std::move(options)) {}

}  // namespace anypay
