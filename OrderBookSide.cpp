#ifndef ORDER_BOOK_SIDE_CPP_INCLUDED
#define ORDER_BOOK_SIDE_CPP_INCLUDED

#include <algorithm>
#include <memory>
#include <string>
#include <vector>
#include "Order.cpp"

using namespace std;

class OrderBookSide
{
    bool isBuySide;
    vector<shared_ptr<Order>> orders;

public:
    explicit OrderBookSide(bool isBuySide) : isBuySide(isBuySide) {}

    bool empty() const { return orders.empty(); }

    shared_ptr<Order> best() const
    {
        if (orders.empty())
            return nullptr;
        return orders.front();
    }

    void removeBest()
    {
        if (!orders.empty())
        {
            orders.erase(orders.begin());
        }
    }

    void insert(const shared_ptr<Order> &order)
    {
        auto it = lower_bound(orders.begin(), orders.end(), order, 
        [&](const shared_ptr<Order> &a, const shared_ptr<Order> &b)
                              {
                                  if (isBuySide)
                                  {
                                      if (a->getPrice() != b->getPrice())
                                          return a->getPrice() > b->getPrice();
                                  }
                                  else
                                  {
                                      if (a->getPrice() != b->getPrice())
                                          return a->getPrice() < b->getPrice();
                                  }
                                  return a->getSequenceNumber() < b->getSequenceNumber(); });
        orders.insert(it, order);
    }
};

#endif