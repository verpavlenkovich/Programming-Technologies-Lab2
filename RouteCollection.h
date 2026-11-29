
#ifndef ROUTE_COLLECTION_H
#define ROUTE_COLLECTION_H

#include "ROUTE.h"

#include <iosfwd>
#include <string>

class RouteCollection {
private:
    ROUTE** routes_;
    int count_;
    int capacity_;

    void reserve(int newCapacity);
    void swap(RouteCollection& other);

public:
    RouteCollection();
    explicit RouteCollection(int capacity);
    RouteCollection(const RouteCollection& other);

    RouteCollection& operator=(const RouteCollection& other);

    ~RouteCollection();

    int getCount() const;

    const ROUTE& get(int index) const;
    void set(int index, const ROUTE& route);

    void addSorted(const ROUTE& route);
    void insertAt(int index, const ROUTE& route);
    void remove(int index);

    void print(std::ostream& out) const;

    bool findByPoint(const std::string& point,
                     std::ostream& out) const;
};

#endif