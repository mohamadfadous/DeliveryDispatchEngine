#include "dispatch.hpp"
#include <iostream>
#include <iomanip>
#include <vector>

int main() {
    using namespace dispatch;
    std::vector<Driver> drivers = {
        {101,"Ahmad",{0,0},2,0}, {102,"Omar",{8,2},1,0}, {103,"Lina",{4,7},2,0}
    };
    std::vector<Order> orders = {
        {201,{1,1},{5,5},2,-1}, {202,{9,2},{12,2},1,-1},
        {203,{3,6},{7,7},3,-1}, {204,{2,0},{8,1},0,-1},
        {205,{4,8},{6,8},1,-1}, {206,{0,1},{2,3},0,-1}
    };
    const auto assignments=assign_greedy(drivers,orders);
    std::cout << "Delivery Dispatch Engine - demo\n";
    std::cout << "Coordinates are synthetic Cartesian units (not real road distances).\n\n";
    for (const auto& a:assignments) {
        const auto driver=find_driver(drivers,a.driver_id);
        std::cout << "Order " << a.order_id << " -> Driver " << a.driver_id
                  << " (" << driver->name << "), pickup distance "
                  << std::fixed << std::setprecision(2) << a.pickup_distance << "\n";
    }
    for (const auto& o:orders) if(o.assigned_driver == -1)
        std::cout << "Order " << o.id << " unassigned (no available capacity)\n";
}
