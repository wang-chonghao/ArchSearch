#include "architecture.hpp"
#include <iostream>

int main() {
    const auto& a = archsearch::generated::arch_4f8953eceee0ba521d59::get_architecture();
    std::cout << "architecture=" << a.id << "\ncomponents=" << a.components.size
              << "\ncomputes=" << a.computes.size << "\nstorages=" << a.storages.size
              << "\nlinks=" << a.links.size << "\ngroups=" << a.groups.size << "\n";
}
