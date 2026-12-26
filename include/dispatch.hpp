#pragma once
#include <string>
#include <vector>
#include <optional>

namespace dispatch {
struct Location { double x{}, y{}; };
struct Driver { int id{}; std::string name; Location position; int capacity{1}; int active_orders{}; };
struct Order { int id{}; Location pickup; Location dropoff; int priority{0}; int assigned_driver{-1}; };
struct Assignment { int order_id; int driver_id; double pickup_distance; };
double distance(Location a, Location b);
std::vector<Assignment> assign_greedy(std::vector<Driver>& drivers, std::vector<Order>& orders);
std::optional<Driver> find_driver(const std::vector<Driver>& drivers, int id);
}
