#include <anypay/anypay.hpp>

#include <iostream>

int main() {
  const anypay::Client client;
  std::cout << client.options() << '\n';
  return anypay::is_event_type("com.anypayx.invoice.paid.v1") ? 0 : 1;
}
