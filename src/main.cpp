import domain.user;

#include <string>
#include <print>

auto main() -> int {
  User u1 { "Jason", 23 }, u2 { "Lauren", 20 };
  std::println("User1 name is {}, and he is {} years old.", u1.get_display_name(), u1.get_age());
  std::println("User2 name is {}, and she is {} years old.", u2.get_display_name(), u2.get_age());
  return 0;
}
