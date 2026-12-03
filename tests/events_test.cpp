#include <gtest/gtest.h>
#include <anypay/events.hpp>

#include <string_view>

TEST(EventTypes, AcceptsWellFormedTypes) {
  for (std::string_view t : {"com.anypayx.invoice.paid.v1", "com.anypayx.invoice.created.v1",
                             "com.anypayx.payment.confirmed.v12", "com.anypayx.invoice.payment2.received.v1"}) {
    EXPECT_TRUE(anypay::is_event_type(t)) << t;
  }
}

TEST(EventTypes, RejectsMalformedTypes) {
  for (std::string_view t :
       {"", "com.anypay.invoice.paid.v1", "anypay.invoice.paid.v1", "com.anypayx.invoice.v1",
        "com.anypayx.invoice.paid", "com.anypayx.invoice.paid.v0", "com.anypayx.invoice.paid.v01",
        "com.anypayx.Invoice.paid.v1", "com.anypayx.invoice_x.paid.v1", "com.anypayx.invoice..paid.v1",
        "com.anypayx.1invoice.paid.v1", "com.anypayx.invoice.paid.v1.", "com.anypayx.invoice.paid.vx",
        "com.anypayx.invoice.paid.v1\n"}) {
    EXPECT_FALSE(anypay::is_event_type(t)) << t;
  }
}
