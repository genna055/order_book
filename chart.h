#pragma once
#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

// Writes the prices as a line chart in an SVG image
inline void saveChart(const std::vector<double>& prices, const std::string& file) {
    if (prices.size() < 2) {
        std::cout << "Not enough prices to draw\n";
        return;
    }
    const double w = 900, h = 400, pad = 50;
    auto [lo, hi] = std::minmax_element(prices.begin(), prices.end());
    double min = *lo, max = *hi;
    double range = max > min ? max - min : 1;

    std::ofstream out(file);
    out << "<svg xmlns='http://www.w3.org/2000/svg' width='" << w << "' height='" << h << "'>"
        << "<rect width='100%' height='100%' fill='white'/>"
        << "<text x='5' y='" << pad << "'>" << max << "</text>"
        << "<text x='5' y='" << h - pad << "'>" << min << "</text>"
        << "<polyline fill='none' stroke='blue' points='";
    for (size_t i = 0; i < prices.size(); i++) {
        double x = pad + (w - 2 * pad) * i / (prices.size() - 1);
        double y = h - pad - (h - 2 * pad) * (prices[i] - min) / range;
        out << x << "," << y << " ";
    }
    out << "'/></svg>\n";
    std::cout << "Chart saved in " << file << '\n';
}