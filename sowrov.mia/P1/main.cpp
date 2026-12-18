#include <iostream>

namespace sowrov
{
    int run()
    {
        long long value;
        long long previous = 0;
        long long before_previous = 0;

        long long current_length = 0;
        long long maximum_length = 0;
        long long local_maximums = 0;

        long long count = 0;
        bool terminated = false;

        while (std::cin >> value)
        {
            if (value == 0)
            {
                terminated = true;
                break;
            }

            ++count;

            if (count == 1)
            {
                current_length = 1;
                maximum_length = 1;
            }
            else
            {
                if (value <= previous)
                {
                    ++current_length;
                }
                else
                {
                    current_length = 1;
                }

                if (current_length > maximum_length)
                {
                    maximum_length = current_length;
                }

                if (count >= 3)
                {
                    if (before_previous < previous &&
                        previous > value)
                    {
                        ++local_maximums;
                    }
                }

                before_previous = previous;
            }

            previous = value;
        }

        if (!terminated)
        {
            std::cerr << "Invalid input\n";
            return 1;
        }

        // MON-DEC
        std::cout << maximum_length << '\n';

        if (count == 0)
        {
            std::cerr << "LOC-MAX cannot be calculated\n";
            return 2;
        }

        // LOC-MAX
        std::cout << local_maximums << '\n';

        return 0;
    }
}

int main()
{
    return sowrov::run();
}
