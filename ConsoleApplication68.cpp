#include <iostream>
#include "httplib.h"
#include <fstream>

using namespace httplib;
using namespace std;

class Car {
public:
    string power, model, mark, vin, color;

    bool isValid() {
        return !power.empty() &&
            !model.empty() &&
            !mark.empty() &&
            !vin.empty() &&
            !color.empty();
    }
};

int main()
{
    Server server;

    server.Get("/", [](const Request&, Response& res)
        {
            ifstream file("public/index.html");
            stringstream st;

            if (file.is_open()) {
                st << file.rdbuf();
                res.set_content(st.str(), "text/html");
            }
            else {
                res.set_content("Error loading HTML", "text/plain");
            }
        });

    server.Post("/car", [](const Request& req, Response& res) {

        if (req.has_param("power") &&
            req.has_param("model") &&
            req.has_param("mark") &&
            req.has_param("vin") &&
            req.has_param("color"))
        {
            Car car;

            car.power = req.get_param_value("power");
            car.model = req.get_param_value("model");
            car.mark = req.get_param_value("mark");
            car.vin = req.get_param_value("vin");
            car.color = req.get_param_value("color");

            if (!car.isValid()) {
                res.set_content("Error: empty fields", "text/plain");
                return;
            }

            ofstream file("cars.txt", ios::app);
            if (file.is_open()) {
                file << car.power << "|"
                    << car.model << "|"
                    << car.mark << "|"
                    << car.vin << "|"
                    << car.color << endl;
                file.close();
            }

            res.set_content("Car saved!", "text/plain");
        }
        else {
            res.set_content("Error: missing fields", "text/plain");
        }
        });

    cout << "Server running at port 8080" << endl;
    server.listen("0.0.0.0", 8080);
}