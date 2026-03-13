#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

template <typename NumericCollection>
double mean(const NumericCollection &data) {
    double sum = 0;
    for (double d : data) sum += d;
    return sum / data.size();
}

template <typename IndexableNumbers>
double median(const IndexableNumbers &data) {
    double median_val = data[data.size() / 2];
    if (data.size() % 2 == 0) median_val = (median_val + data[data.size() / 2 - 1]) / 2;
    return median_val;
}

template <typename SortedSequence>
auto mode(const SortedSequence &data) {
    auto position = data.begin();  // an iterator referencing the first element
    auto mode_val = *position;     // `*iterator` "dereferences" an iterator to get what it points to
    auto previous = *position;
    int mode_count = 1;
    int repeat_count = 1;
    // (any STL container).end() gets an iterator representing "past the end" of the container
    for (++position; position != data.end(); ++position) {  // ++iterator moves the iterator forward
        if (*position == previous) {
            ++repeat_count;
            if (repeat_count > mode_count) {
                mode_count = repeat_count;
                mode_val = *position;
            }
        } else {
            repeat_count = 1;
        }
        previous = *position;
    }
    return mode_val;
}

int main() {
    std::vector<std::string> date;
    std::vector<std::string> time;
    std::vector<int> value;

    std::vector<std::string> all_data;
    for (std::string token; std::cin >> token;) {
        all_data.push_back(token);
    }

    for (size_t i = 0; i < all_data.size(); i += 3) {
        date.push_back(all_data[i]);
        time.push_back(all_data[i + 1]);
        int p = std::stoi(all_data[i + 2]);  // convert string to int
        value.push_back(p);
    }
    // utilizing max_element and min_element to find max values
    int max = *std::max_element(value.begin(), value.end());
    int min = *std::min_element(value.begin(), value.end());

    // converting iterator to index using distance(); iterator was position of max/min
    int idx_max = std::distance(value.begin(), std::find(value.begin(), value.end(), max));
    int idx_min = std::distance(value.begin(), std::find(value.begin(), value.end(), min));

    // sorting here is crucial because we need to keep corresponding
    // indexes up to this point for time and data in other vectors
    std::sort(value.begin(), value.end());
    int mode_instances = std::count(value.begin(), value.end(), mode(value));

    std::cout << "Count: " << value.size() << '\n'
              << "Max: " << max << " @ " << date[idx_max] << ' ' << time[idx_max] << '\n'
              << "Min: " << min << " @ " << date[idx_min] << ' ' << time[idx_min] << '\n'
              << "Mean: " << mean(value) << '\n'
              << "Median: " << median(value) << '\n'
              << "Mode: " << mode(value) << " (" << mode_instances << " instances)" << '\n';
}
