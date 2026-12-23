module;

#include <string>

export module domain.user;

export class User {
private:
    std::string display_name { "" };
    int age { 0 };
public:
    User() = default;
    User(std::string display_name, int age);
    void set_display_name(this User &self, std::string display_name);
    std::string get_display_name();
    void set_age(this User &self, int age);
    int get_age();
};
