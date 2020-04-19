#include <iostream>
#include <vector>
#include <string>
using namespace std::literals;

struct Month {
    int length;
    std::string name;
};

int main() {
    // We could use gigantic if-else cascades instead of std::vectors, but this way it's much clearer.

    // clang-format off
    auto months {std::vector {
        Month {31, "January"s},
        Month {28, "February"s},
        Month {31, "March"s},
        Month {30, "April"s},
        Month {31, "May"s},
        Month {30, "June"s},
        Month {31, "July"s},
        Month {31, "August"s},
        Month {30, "September"s},
        Month {31, "October"s},
        Month {30, "November"s},
        Month {31, "December"s}
    }};

    auto weekdays {std::vector {
        "Monday"s,
        "Tuesday"s,
        "Wednesday"s,
        "Thursday"s,
        "Friday"s,
        "Saturday"s,
        "Sunday"s
    }};
    // clang-format on

    auto day {0};
    for (auto month : months) {
        for (auto first_of_month {day}; day - first_of_month < month.length; day = day + 1) {
            // Feel free to handle low numbers separately so you can print 1st instead of 1th.
            std::cout << weekdays.at(day % 7) << " the " << day - first_of_month + 1 << "th of "
                      << month.name << std::endl;
        }
        std::cout << std::endl;
    }
    return 0;
}

// If we had created separate std::vectors of month lengths and names,
// we couldn't have used a for-each loop to iterate over the months
// because we would have needed an index to get elements from both std::vectors:

//  for (auto i {0}; i < 12; i = i + 1) {
//      auto name {month_names.at(i)};
//      auto length {month_lengths.at(i)};
