#ifndef ORDER_BOOK_CPP_INCLUDED
#define ORDER_BOOK_CPP_INCLUDED

#include <algorithm>
#include <memory>
#include <string>
#include "Order.cpp"
#include "OrderBookSide.cpp"
#include "ExecutionBook.cpp"

using namespace std;

class OrderBook
{
    string instrument;
    OrderBookSide buySide;
    OrderBookSide sellSide;

public:
    explicit OrderBook(const string &instrument) : instrument(instrument), buySide(true), sellSide(false) {}

    const string &getInstrument() const { return instrument; }

    void processIncoming(const shared_ptr<Order> &incoming, ExecutionBook &execBook)
    {
        OrderBookSide &aggressiveSide = incoming->isBuy() ? buySide : sellSide;
        // where this order will rest if it doesn’t fully trade
        OrderBookSide &passiveSide = incoming->isBuy() ? sellSide : buySide;
        // the opposite side we try to match against now

        bool anyTrade = false;

        while (incoming->getRemainingQuantity() > 0 && !passiveSide.empty())
        {
            auto bestPassive = passiveSide.best();
            if (!bestPassive)
                break;

            if (incoming->isBuy())
            {
                if (incoming->getPrice() < bestPassive->getPrice())
                    break;
            }
            else
            {
                if (incoming->getPrice() > bestPassive->getPrice())
                    break;
            }

            anyTrade = true;

            int tradedQty = min(incoming->getRemainingQuantity(), bestPassive->getRemainingQuantity());
            double tradePrice = bestPassive->getPrice();

            incoming->reduceQuantity(tradedQty);
            bestPassive->reduceQuantity(tradedQty);

            int incomingStatus = incoming->isFilled() ? ExecutionReport::Fill : ExecutionReport::Pfill;
            execBook.add(ExecutionReport(incoming->getOrderId(), incoming->getClientOrderId(),
                                         incoming->getInstrument(), incoming->getSide(), tradePrice, tradedQty, incomingStatus,
                                         ""));

            int passiveStatus = bestPassive->isFilled() ? ExecutionReport::Fill : ExecutionReport::Pfill;

            int passiveQuantityForReport = bestPassive->isFilled() ? tradedQty
                                                                   : bestPassive->getRemainingQuantity();

            execBook.add(ExecutionReport(bestPassive->getOrderId(), bestPassive->getClientOrderId(), bestPassive->getInstrument(),
                                         bestPassive->getSide(), tradePrice, passiveQuantityForReport, passiveStatus, ""));

            if (bestPassive->isFilled())
            {
                passiveSide.removeBest();
            }
        }

        if (incoming->getRemainingQuantity() > 0)
        {
            if (!anyTrade)
            {
                execBook.add(ExecutionReport(incoming->getOrderId(), incoming->getClientOrderId(),
                                             incoming->getInstrument(), incoming->getSide(),
                                             incoming->getPrice(), incoming->getRemainingQuantity(),
                                             ExecutionReport::New, ""));
            }

            aggressiveSide.insert(incoming);
        }
    }
};

#endif