#ifndef EXECUTION_REPORT_CPP_INCLUDED
#define EXECUTION_REPORT_CPP_INCLUDED

#include <string>
#include <sstream>
#include <chrono>
#include <iomanip>
#include <iostream>

using namespace std;

class ExecutionReport
{
public:
    enum Status
    {
        New = 0,
        Rejected = 1,
        Fill = 2,
        Pfill = 3
    };

private:
    string orderId;
    string clientOrderId;
    string instrument;
    int side;
    double price;
    int quantity;
    int status;
    string reason;
    string transactionTime;

public:
    ExecutionReport(const string &orderId, const string &clientOrderId, const string &instrument, int side, double price, int quantity, int status, const string &reason)
        : orderId(orderId), clientOrderId(clientOrderId), instrument(instrument), side(side),
          price(price), quantity(quantity), status(status), reason(reason)
    {
        using namespace chrono;

        auto now = system_clock::now();
        auto ms = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;
        time_t tt = system_clock::to_time_t(now);
        tm tm{};

#if defined(_WIN32)
        localtime_s(&tm, &tt);
#else
        localtime_r(&tt, &tm);
#endif

        ostringstream oss;
        oss << put_time(&tm, "%Y%m%d-%H%M%S")
            << '.' << setw(3) << setfill('0') << ms.count();
        transactionTime = oss.str();
    }

    const string &getClientOrderId() const { return clientOrderId; }

    string getStatusString() const
    {
        switch (status)
        {
        case New:
            return "New";
        case Rejected:
            return "Rejected";
        case Fill:
            return "Fill";
        case Pfill:
            return "Pfill";
        default:
            return "Unknown";
        }
    }

    static string csvHeader()
    {
        return "OrderID,ClientOrderID,Instrument,Side,Status,Quantity,Price,Reason,TransactionTime";
    }

    string toCsvRow() const
    {
        ostringstream oss;
        oss << orderId << ','
            << clientOrderId << ','
            << instrument << ','
            << side << ','
            << getStatusString() << ','
            << quantity << ','
            << fixed << setprecision(2) << price << ','
            << reason << ','
            << transactionTime;
        return oss.str();
    }

    void toString() const
    {
        const size_t W = 28;

        auto pad = [](const string &s, size_t width)
        {
            if (s.size() >= width)
                return s;
            return s + string(width - s.size(), ' ');
        };

        string c1 = string("OrderID: ") + orderId;
        string c2 = string("ClientOrderID: ") + clientOrderId;
        string c3 = string("Instrument: ") + instrument;
        cout << pad(c1, W) << pad(c2, W) << c3 << '\n';

        c1 = string("Side: ") + (side == New || side == Rejected || side == Fill || side == Pfill ? to_string(side) : to_string(side));
        c2 = string("Status: ") + getStatusString();
        c3 = string("Quantity: ") + to_string(quantity);
        cout << pad(c1, W) << pad(c2, W) << c3 << '\n';

        c1 = string("Price: ") + to_string(price);
        c2 = string("Reason: ") + reason;
        string c4 = string("TxnTime: ") + transactionTime;
        cout << pad(c1, W) << pad(c2, W) << c4 << '\n';
    }
};

#endif