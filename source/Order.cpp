#ifndef ORDER_CPP_INCLUDED
#define ORDER_CPP_INCLUDED

#include <string>
#include <iomanip>

using namespace std;

class Order
{
public:
    enum Side
    {
        Buy = 1,
        Sell = 2
    };

private:
    string clientOrderId;
    string orderId;
    string instrument;
    int side;
    int quantity;
    int remainingQuantity;
    double price;
    long long sequenceNumber;

public:
    Order(const string &clientOrderId, const string &orderId, const string &instrument, int side,
          int quantity, double price, long long sequenceNumber)
        : clientOrderId(clientOrderId),
          orderId(orderId),
          instrument(instrument),
          side(side),
          quantity(quantity),
          remainingQuantity(quantity),
          price(price),
          sequenceNumber(sequenceNumber)
    {
    }

    const string &getClientOrderId() const { return clientOrderId; }
    const string &getOrderId() const { return orderId; }
    const string &getInstrument() const { return instrument; }
    int getSide() const { return side; }
    int getQuantity() const { return quantity; }
    int getRemainingQuantity() const { return remainingQuantity; }
    double getPrice() const { return price; }
    long long getSequenceNumber() const { return sequenceNumber; }

    bool isBuy() const { return side == Buy; }
    bool isSell() const { return side == Sell; }
    bool isFilled() const { return remainingQuantity == 0; }

    void reduceQuantity(int tradedQty)
    {
        if (tradedQty <= 0)
            return;
        if (tradedQty >= remainingQuantity)
        {
            remainingQuantity = 0;
        }
        else
        {
            remainingQuantity -= tradedQty;
        }
    }

    static bool validateFields(const string &clientOrderId, const string &instrument, int side, int quantity, double price, string &reason)
    {
        if (instrument.empty())
        {
            reason = "Missing field";
            return false;
        }

        if (!(instrument == "Rose" || instrument == "Lavender" || instrument == "Lotus" || instrument == "Tulip" || instrument == "Orchid"))
        {
            reason = "Invalid instrument";
            return false;
        }

        if (!(side == 1 || side == 2))
        {
            reason = "Invalid side";
            return false;
        }

        if (quantity < 10 || quantity > 1000)
        {
            reason = "Invalid quantity";
            return false;
        }

        if (quantity % 10 != 0)
        {
            reason = "Invalid quantity";
            return false;
        }

        if (price <= 0.0)
        {
            reason = "Invalid price";
            return false;
        }

        if (clientOrderId.size() > 7)
        {
            reason = "Invalid client order id length";
            return false;
        }

        if (clientOrderId.empty())
        {
            reason = "Missing field";
            return false;
        }

        return true;
    }

    void toString() const
    {

        auto pad = [](const string &s, size_t width)
        {
            if (s.size() >= width)
                return s;
            return s + string(width - s.size(), ' ');
        };

        const size_t W = 25;

        string c1 = "ClientOrderID: " + clientOrderId;
        string c2 = "OrderID: " + orderId;
        string c3 = "Instrument: " + instrument;
        cout << pad(c1, W) << pad(c2, W) << c3 << '\n';

        c1 = "Side: " + string(side == Buy ? "Buy" : "Sell");
        c2 = "Quantity: " + to_string(quantity);
        c3 = "Qty: " + to_string(remainingQuantity);
        cout << pad(c1, W) << pad(c2, W) << c3 << '\n';

        c1 = "Price: " + to_string(price);
        c2 = "SeqNo: " + to_string(sequenceNumber);
        cout << pad(c1, W) << pad(c2, W) << '\n';
    }
};

#endif