#include "my_library/example/example.hpp"

int main()
{
    if (my_library::example::message() != "Hello from my_library!")
    {
        return 1;
    }

    return 0;
}
