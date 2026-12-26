#include "dispatch.hpp"
#include <cassert>
#include <cmath>
#include <stdexcept>
#include <vector>
#include <iostream>
using namespace dispatch;
int main() {
    assert(std::abs(distance({0,0},{3,4})-5.0)<1e-9);
    std::vector<Driver> ds={{2,"Far",{10,0},1,0},{1,"Near",{0,0},1,0}};
    std::vector<Order> os={{10,{1,0},{0,0},0,-1},{11,{9,0},{0,0},1,-1},{12,{2,0},{0,0},0,-1}};
    auto as=assign_greedy(ds,os);
    assert(as.size()==2);
    assert(as[0].order_id==11 && as[0].driver_id==2);
    assert(as[1].order_id==10 && as[1].driver_id==1);
    assert(os[2].assigned_driver==-1);
    assert(ds[0].active_orders==1 && ds[1].active_orders==1);
    assert(find_driver(ds,1).has_value() && !find_driver(ds,99).has_value());
    bool threw=false;
    try { std::vector<Driver> bad={{1,"A",{},1,0},{1,"B",{},1,0}}; std::vector<Order> empty; assign_greedy(bad,empty); }
    catch (const std::invalid_argument&) { threw=true; }
    assert(threw);
    std::cout << "All tests passed\n";
}
