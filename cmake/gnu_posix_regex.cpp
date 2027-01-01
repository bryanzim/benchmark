#include <gnuregex.h>

#include <string>

int main()
{
    const std::string str{ "test0159" };
    regex_t re{};
    const int ec{ ::regcomp(&re, "^[a-z]+[0-9]+$", REG_EXTENDED | REG_NOSUB) };
    if (ec != 0)
    {
        return ec;
    }
    return ::regexec(&re, str.c_str(), 0U, nullptr, 0) ? -1 : 0;
}
