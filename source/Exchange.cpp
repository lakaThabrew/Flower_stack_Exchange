#ifndef EXCHANGE_CPP_INCLUDED
#define EXCHANGE_CPP_INCLUDED

#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

#include "OrderBook.cpp"

using namespace std;
class Exchange
{
    map<string, OrderBook> books;
    ExecutionBook executionBook;
    int nextOrderId{1};
    long long nextSequence{1};

public:
    Exchange()
    {
        books.emplace("Rose", OrderBook("Rose"));
        books.emplace("Lavender", OrderBook("Lavender"));
        books.emplace("Lotus", OrderBook("Lotus"));
        books.emplace("Tulip", OrderBook("Tulip"));
        books.emplace("Orchid", OrderBook("Orchid"));
    }

    int run(const string &inputPath, const string &outputPath)
    {
        cout << "Processing orders from: " << inputPath << endl;
        cout << "================================================================" << endl;

        cout << "Orders read: " << endl
             << endl;

        ifstream in(inputPath);
        if (!in.is_open())
        {
            cerr << "Failed to open input file: " << inputPath << endl;
            return 1;
        }

        string line;
        bool firstLine = true;

        while (getline(in, line))
        {
            if (line.empty())
                continue;

            vector<string> fields = splitCsv(line);
            if (firstLine && looksLikeHeader(fields))
            {
                firstLine = false;
                continue;
            }

            firstLine = false;

            if (fields.size() < 5)
            {
                string orderId = generateOrderId();
                string clientOrderId = fields.empty() ? "" : fields[0];
                string instrument = fields.size() > 1 ? fields[1] : "";

                string sideStr = fields.size() > 2 ? fields[2] : "";
                string qtyStr = fields.size() > 3 ? fields[3] : "";
                string priceStr = fields.size() > 4 ? fields[4] : "";

                int side = 0;
                int quantity = 0;
                double price = 0.0;

                if (!sideStr.empty())
                    parseInt(sideStr, side);
                if (!qtyStr.empty())
                    parseInt(qtyStr, quantity);
                if (!priceStr.empty())
                    parseDouble(priceStr, price);

                Order order = Order(clientOrderId, orderId, instrument, side, quantity, price, 0);
                order.toString();
                cout << endl;

                executionBook.add(ExecutionReport(orderId, clientOrderId, instrument, side, price, quantity, ExecutionReport::Rejected, "Missing field"));
                continue;
            }

            const string &clientOrderId = fields[0];
            const string &instrument = fields[1];
            const string &sideStr = fields[2];
            const string &qtyStr = fields[3];
            const string &priceStr = fields[4];

            if (instrument.empty())
            {
                string orderId = generateOrderId();

                int side = 0;
                int quantity = 0;
                double price = 0.0;

                if (!sideStr.empty())
                    parseInt(sideStr, side);
                if (!qtyStr.empty())
                    parseInt(qtyStr, quantity);
                if (!priceStr.empty())
                    parseDouble(priceStr, price);

                executionBook.add(ExecutionReport(orderId, clientOrderId, instrument, side, price, quantity, ExecutionReport::Rejected, "Missing field"));

                Order order = Order(clientOrderId, orderId, instrument, side, quantity, price, -1);
                order.toString();
                cout << endl;

                continue;
            }

            if (!(instrument == "Rose" || instrument == "Lavender" || instrument == "Lotus" || instrument == "Tulip" || instrument == "Orchid"))
            {
                string orderId = generateOrderId();

                int side = 0;
                int quantity = 0;
                double price = 0.0;

                if (!sideStr.empty())
                    parseInt(sideStr, side);
                if (!qtyStr.empty())
                    parseInt(qtyStr, quantity);
                if (!priceStr.empty())
                    parseDouble(priceStr, price);

                executionBook.add(ExecutionReport(orderId, clientOrderId, instrument, side, price, quantity, ExecutionReport::Rejected, "Invalid instrument"));

                Order order = Order(clientOrderId, orderId, instrument, side, quantity, price, -1);
                order.toString();
                cout << endl;

                continue;
            }

            if (clientOrderId.empty() || sideStr.empty() || qtyStr.empty() || priceStr.empty())
            {
                string orderId = generateOrderId();

                int side = 0;
                int quantity = 0;
                double price = 0.0;

                if (!sideStr.empty())
                    parseInt(sideStr, side);
                if (!qtyStr.empty())
                    parseInt(qtyStr, quantity);
                if (!priceStr.empty())
                    parseDouble(priceStr, price);

                executionBook.add(ExecutionReport(orderId, clientOrderId, instrument, side, price, quantity, ExecutionReport::Rejected, "Missing field"));

                Order order = Order(clientOrderId, orderId, instrument, side, quantity, price, -1);
                order.toString();
                cout << endl;

                continue;
            }

            int side = 0;
            int quantity = 0;
            double price = 0.0;

            bool sideOk = parseInt(sideStr, side);
            bool qtyOk = parseInt(qtyStr, quantity);
            bool priceOk = parseDouble(priceStr, price);

            if (!sideOk || !qtyOk || !priceOk)
            {
                string orderId = generateOrderId();
                string reason;

                if (!sideOk)
                    reason = "Invalid side";
                else if (!qtyOk)
                    reason = "Invalid quantity";
                else
                    reason = "Invalid price";

                executionBook.add(ExecutionReport(orderId, clientOrderId, instrument, side, price, quantity, ExecutionReport::Rejected, reason));

                Order order = Order(clientOrderId, orderId, instrument, side, quantity, price, -1);
                order.toString();
                cout << endl;

                continue;
            }

            string reason;
            if (!Order::validateFields(clientOrderId, instrument, side, quantity, price, reason))
            {
                string orderId = generateOrderId();
                executionBook.add(ExecutionReport(orderId, clientOrderId, instrument, side, price, quantity, ExecutionReport::Rejected, reason));

                Order order = Order(clientOrderId, orderId, instrument, side, quantity, price, -1);
                order.toString();
                cout << endl;

                continue;
            }

            auto it = books.find(instrument);
            if (it == books.end())
            {
                string orderId = generateOrderId();
                executionBook.add(ExecutionReport(orderId, clientOrderId, instrument, side, price, quantity, ExecutionReport::Rejected, "Invalid instrument"));

                Order order = Order(clientOrderId, orderId, instrument, side, quantity, price, -1);
                order.toString();
                cout << endl;

                continue;
            }

            string orderId = generateOrderId();
            auto order = make_shared<Order>(clientOrderId, orderId, instrument, side, quantity, price, nextSequence++);

            order->toString();
            cout << endl;

            it->second.processIncoming(order, executionBook);
        }
        cout << "===============================================" << endl;

        if (!executionBook.writeCsv(outputPath))
        {
            cerr << "Failed to write output file: " << outputPath << endl;
            return 1;
        }
        executionBook.printToConsole();
        cout << "===============================================" << endl
             << endl;
        cout << "Execution reports written to: " << outputPath << endl;

        return 0;
    }

private:
    string generateOrderId()
    {
        ostringstream oss;
        oss << "ord" << nextOrderId++;
        return oss.str();
    }

    static vector<string> splitCsv(const string &line)
    {
        vector<string> columns;
        string part;
        stringstream ss(line);

        while (getline(ss, part, ','))
        {
            while (!part.empty() && (part.back() == '\r' || part.back() == '\n' || part.back() == ' ' || part.back() == '\t'))
            {
                part.pop_back();
            }
            size_t start = 0;
            while (start < part.size() && (part[start] == ' ' || part[start] == '\t'))
            {
                ++start;
            }
            columns.push_back(part.substr(start));
        }

        return columns;
    }

    static bool looksLikeHeader(const vector<string> &columns)
    {
        return !columns.empty() && (columns[0] == "ClientOrderID" || columns[0] == "Cl.Ord.ID");
    }

    static bool parseInt(const string &s, int &value)
    {
        try
        {
            size_t pos = 0;
            int v = stoi(s, &pos);
            if (pos != s.size())
                return false;
            value = v;
            return true;
        }
        catch (...)
        {
            return false;
        }
    }

    static bool parseDouble(const string &s, double &value)
    {
        try
        {
            size_t pos = 0;
            double v = stod(s, &pos);
            if (pos != s.size())
                return false;
            value = v;
            return true;
        }
        catch (...)
        {
            return false;
        }
    }
};

#endif