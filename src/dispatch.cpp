#include "dispatch.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <unordered_set>

namespace dispatch {
double distance(Location a, Location b) { return std::hypot(a.x-b.x, a.y-b.y); }
std::optional<Driver> find_driver(const std::vector<Driver>& drivers, int id) {
    for (const auto& d : drivers) if (d.id == id) return d;
    return std::nullopt;
}
std::vector<Assignment> assign_greedy(std::vector<Driver>& drivers, std::vector<Order>& orders) {
    std::unordered_set<int> driver_ids, order_ids;
    for (const auto& d : drivers) {
        if (!driver_ids.insert(d.id).second || d.capacity < 0 || d.active_orders < 0 || d.active_orders > d.capacity)
            throw std::invalid_argument("Invalid or duplicate driver");
    }
    for (const auto& o : orders) {
        if (!order_ids.insert(o.id).second || o.assigned_driver != -1)
            throw std::invalid_argument("Invalid, duplicate or already assigned order");
    }
    std::vector<std::size_t> sequence(orders.size());
    for (std::size_t i=0;i<sequence.size();++i) sequence[i]=i;
    std::stable_sort(sequence.begin(),sequence.end(),[&](auto a,auto b){
        if (orders[a].priority != orders[b].priority) return orders[a].priority > orders[b].priority;
        return orders[a].id < orders[b].id;
    });
    std::vector<Assignment> result;
    for (auto oi : sequence) {
        auto& order=orders[oi];
        std::size_t best=drivers.size();
        double best_dist=std::numeric_limits<double>::infinity();
        for (std::size_t i=0;i<drivers.size();++i) {
            const auto& d=drivers[i];
            if (d.active_orders >= d.capacity) continue;
            const double dist=distance(d.position,order.pickup);
            if (dist < best_dist || (dist == best_dist && (best == drivers.size() || d.id < drivers[best].id))) {
                best=i; best_dist=dist;
            }
        }
        if (best != drivers.size()) {
            order.assigned_driver=drivers[best].id;
            ++drivers[best].active_orders;
            result.push_back({order.id,drivers[best].id,best_dist});
        }
    }
    return result;
}
}
