#include <iostream>
#include <fstream>
#include "tsp.hpp"

using namespace std;

int main(){
    ifstream in("tsp_100_1");
    int n; 
    in >> n;

    vector<Point> p(n);
    vector<int> initial_route(n);
    for (int i = 0; i < n; i++){
        in >> p[i].x >> p[i].y;
        initial_route[i] = i;
    }

    vector<int> route = initial_route;
    tsp_2opt(route, p);
    cout << "2-opt distance: " << get_total_dist(route, p) << endl;

    tsp_3opt(route, p);
    cout << "3-opt distance: " << get_total_dist(route, p) << endl;

    return 0;
}