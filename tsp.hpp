#ifndef TSP_HPP
#define TSP_HPP

#include <vector>

struct Point{ 
    double x, y; 
};

double dist(Point a, Point b);
double get_total_dist(const std::vector<int>& route, const std::vector<Point>& p);
void tsp_2opt(std::vector<int>& route, const std::vector<Point>& p);
void tsp_3opt(std::vector<int>& route, const std::vector<Point>& p);
void new_route(std::vector<int>& route, int i, int j, int k, int opt);

#endif