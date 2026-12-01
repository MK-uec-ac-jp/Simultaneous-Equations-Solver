#ifndef SOLVE_HPP
#define SOLVE_HPP

#include<vector>
#include<optional>

std::optional<std::vector<long double>> solve(
    std::vector<std::vector<long double>>& A,
    std::vector<long double>& b
);

#endif