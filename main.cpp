#include <iostream>
#include <string>
#include "./source/Exchange.cpp"

using namespace std;

int main(int argc, char *argv[])
{
    string inputPath = argc > 1 ? argv[1] : "./test/input/orders.csv";
    string outputPath = argc > 2 ? argv[2] : "./test/output/execution_rep.csv";

    Exchange exchange;
    cout << "+--------------------------------------------------------------+" << endl;
    cout << "|            Welcome to the LSEG C++ Trading Engine            |" << endl;
    cout << "+--------------------------------------------------------------+" << endl << endl;
    return exchange.run(inputPath, outputPath);
}