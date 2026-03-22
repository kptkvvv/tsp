#include "tsp.hpp"
#include <cmath>
#include <algorithm>

using namespace std;

double dist(Point a, Point b){
    return sqrt((a.x - b.x)*(a.x - b.x) + (a.y - b.y)*(a.y - b.y));
}

double get_total_dist(const vector<int>& route, const vector<Point>& p){
    double total = 0;
    int n = route.size();
    for (int i = 0; i < n; i++) 
        total += dist(p[route[i]], p[route[(i + 1) % n]]);
    return total;
}

void tsp_2opt(vector<int>& route, const vector<Point>& p){
    int n = route.size();
    bool improved = true;
    while (improved){
        improved = false;
        for (int i = 1; i < n - 1; i++){
            for (int j = i + 1; j < n; j++){
                double old_d = dist(p[route[i-1]], p[route[i]]) + dist(p[route[j]], p[route[(j+1)%n]]);
                double new_d = dist(p[route[i-1]], p[route[j]]) + dist(p[route[i]], p[route[(j+1)%n]]);
                if (old_d - new_d > 0.0001){
                    reverse(route.begin() + i, route.begin() + j + 1);
                    improved = true;
                }
            }
        }
    }
}


void new_route(vector<int>& route, int i, int j, int k, int opt){
    // A B C D
    if (opt == 1) // A rB C D
        reverse(route.begin() + i, route.begin() + j); 
    else if (opt == 2) // A B rC D
        reverse(route.begin() + j, route.begin() + k); 
    else if (opt == 3) // A rBC D
        reverse(route.begin() + i, route.begin() + k); 
    else if (opt == 4){ // A C B D
        reverse(route.begin() + i, route.begin() + j);
        reverse(route.begin() + j, route.begin() + k);
        reverse(route.begin() + i, route.begin() + k);
    } 
    else if (opt == 5){ // A C rB D
        reverse(route.begin() + j, route.begin() + k);
        reverse(route.begin() + i, route.begin() + k);
    } 
    else if (opt == 6){ // A rC B D
        reverse(route.begin() + i, route.begin() + j);
        reverse(route.begin() + i, route.begin() + k);
    } 
    else if (opt == 7){ //  A rB rC D
        reverse(route.begin() + i, route.begin() + j);
        reverse(route.begin() + j, route.begin() + k);
    }
}



void tsp_3opt(vector<int>& route, const vector<Point>& p){
    int n = route.size();
    bool improved = true;
    while (improved){
        improved = false;
        for (int i = 1; i < n - 2 && !improved; i++){
            for (int j = i + 1; j < n - 1 && !improved; j++){
                for (int k = j + 1; k < n && !improved; k++){
                    int a = route[i-1], b = route[i];
                    int c = route[j-1], d = route[j];
                    int e = route[k-1], f = route[k % n];

                    double d0 = dist(p[a], p[b]) + dist(p[c], p[d]) + dist(p[e], p[f]);

                    double d1 = dist(p[a], p[c]) + dist(p[b], p[d]) + dist(p[e], p[f]);
                    double d2 = dist(p[a], p[b]) + dist(p[c], p[e]) + dist(p[d], p[f]);
                    double d3 = dist(p[a], p[e]) + dist(p[d], p[c]) + dist(p[b], p[f]);
                    double d4 = dist(p[a], p[d]) + dist(p[e], p[b]) + dist(p[c], p[f]);
                    double d5 = dist(p[a], p[e]) + dist(p[d], p[b]) + dist(p[c], p[f]);
                    double d6 = dist(p[a], p[d]) + dist(p[e], p[c]) + dist(p[b], p[f]);
                    double d7 = dist(p[a], p[c]) + dist(p[b], p[e]) + dist(p[d], p[f]);

                    double results[] = {0, d1, d2, d3, d4, d5, d6, d7};
                    int best_route = -1;
                    double best_dist = d0;

                    for (int s = 1; s <= 7; s++){
                        if (best_dist - results[s] > 0.1){
                            best_dist = results[s];
                            best_route = s;
                        }
                    }

                    if (best_route != -1){
                        new_route(route, i, j, k, best_route);
                        improved = true;
                    }
                }
            }
        }
    }
}