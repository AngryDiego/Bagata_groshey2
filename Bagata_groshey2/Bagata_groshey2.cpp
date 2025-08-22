#include <iostream>
#include <cpr/cpr.h>
#include "json.hpp"
#include <string>

using json = nlohmann::json;

int main() {
    std::string api_key = "0aaedc20b37ce7cbd0d756a28f082af4";

    std::string url = "https://api.exchangeratesapi.io/v1/convert?access_key=" + api_key;

    //https://api.exchangeratesapi.io/v1/convert?access_key=0aaedc20b37ce7cbd0d756a28f082af4&from=USD&to=EUR&amount=100

    std::string part1;
    std::cout << "Enter curency from :" << std::endl;
    std::getline(std::cin, part1);

    std::string part2;
    std::cout << "Enter curency to :" << std::endl;
    std::getline(std::cin, part2);

    int amount;
    std::cout << "Enter amount :" << std::endl;
    std::cin >> amount;
    std::cin.ignore();

    url += "&from=" + part1 + "&to=" + part2 + "&amount=" + std::to_string(amount);

    auto r = cpr::Get(cpr::Url(url));

    if (r.status_code != 200) {
        std::cerr << "Error :" << r.status_code << std::endl << r.error.message << std::endl;
        return 1;
    }
    try {
        json data = json::parse(r.text);// transforming into data text



        double result = data["result"];
        
        //double result = data["quotes"]["USD" + part2];

        std::cout << result << std::endl;
    }
    catch (std::exception& e) {
        std::cerr << "json.parse error" << e.what() << std::endl;
    }
}