#include <gtest/gtest.h>
#include <anypay/anypay.hpp>

#include <sstream>
#include <string>

TEST(Client, DefaultsPointAtProduction) {
  const anypay::Client client;
  EXPECT_EQ(client.options().base_url, "https://api.anypayx.com");
  EXPECT_TRUE(client.options().access_token.empty());
  EXPECT_EQ(client.options().user_agent, std::string("anypay-cpp/") + anypay::version);
}

TEST(Client, AcceptsTokenAndBaseUrl) {
  anypay::Options options;
  options.access_token = "test-token";
  options.base_url = "http://localhost:8000";
  const anypay::Client client{options};
  EXPECT_EQ(client.options().access_token, "test-token");
  EXPECT_EQ(client.options().base_url, "http://localhost:8000");
}

TEST(Client, AggregateInitTakesTheTokenFirst) {
  const anypay::Client client{anypay::Options{"test-token"}};
  EXPECT_EQ(client.options().access_token, "test-token");
  EXPECT_EQ(client.options().base_url, anypay::default_base_url);
}

TEST(Client, StringFormRedactsTheToken) {
  anypay::Options options;
  options.access_token = "super-secret-token";
  std::ostringstream os;
  os << options;
  for (const std::string& text : {os.str(), anypay::to_string(options)}) {
    EXPECT_EQ(text.find("super-secret-token"), std::string::npos) << text;
    EXPECT_NE(text.find("<redacted>"), std::string::npos) << text;
  }
}

TEST(Version, IsSemver) {
  EXPECT_STREQ(anypay::version, "0.0.0");
  EXPECT_EQ(anypay::version_major, 0);
}
