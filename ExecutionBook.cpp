#ifndef EXECUTION_BOOK_CPP_INCLUDED
#define EXECUTION_BOOK_CPP_INCLUDED

#include <fstream>
#include <string>
#include <vector>
#include "ExecutionReport.cpp"

using namespace std;

class ExecutionBook
{
    vector<ExecutionReport> reports;

public:
    void add(const ExecutionReport &report)
    {
        reports.push_back(report);
    }

    bool writeCsv(const string &filePath) const
    {
        ofstream out(filePath);
        if (!out.is_open())
        {
            return false;
        }

        out << ExecutionReport::csvHeader() << '\n';
        for (const auto &r : reports)
        {
            out << r.toCsvRow() << '\n';
        }
        return true;
    }

    void printToConsole() const
    {
        cout << "Execution reports: " << endl << endl;
        for (const auto &r : reports)
        {
            r.toString();
            cout << endl;
        }
    }
};

#endif