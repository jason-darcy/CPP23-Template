module;

#include <string>

module domain.user;

User::User(std::string display_name, int age) : display_name { display_name }, age { age } {}

void User::set_display_name(this User &self, std::string display_name) {
    self.display_name = display_name;
}

std::string User::get_display_name() {
    return display_name;
}

void User::set_age(this User &self, int age) {
    self.age = age;
}

int User::get_age() {
    return age;
}
