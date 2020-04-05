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

    auto months {std::vector<Month> {
        {31, "January"s},
        {28, "February"s},
        {31, "March"s},
        {30, "April"s},
        {31, "May"s},
        {30, "June"s},
        {31, "July"s},
        {31, "August"s},
        {30, "September"s},
        {31, "October"s},
        {30, "November"s},
        {31, "December"s}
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

    auto day {0};
    for (auto month : months) {
        for (auto first_of_month {day}; day - first_of_month < month.length; day = day + 1) {
            // Feel free to handle low numbers separately so you can print 1st instead of 1th.
            std::cout << weekdays.at(day % 7) << " the " << day - first_of_month + 1
                << "th of " << month.name << std::endl;
        }
        std::cout << std::endl;
    }
    return 0;
}

// If we had created separate std::vectors of month lengths and names,
// we couldn't have used a for-each loop to iterate over the months
// because we would have needed an index to get elements from both std::vectors:

//  for (auto i {0}; i < 12; ++i) {
//      auto name {month_names.at(i)};
//      auto length {month_lengths.at(i)};
