
#include <iostream>
#include <string>
#include <vector>


class Sensor {
    private:
        std::string sensorID;
        std::string model;
        std::string location;
        int installationYear;
        double samplingRateHz;
        double powerDrawMw;
        bool isOutOfOrder;

    public:
        Sensor()
            : sensorID(""), model(""), location(""),
            installationYear(0), samplingRateHz(0.0),
            powerDrawMw(0.0), isOutOfOrder(true) {}

        Sensor(std::string sensorID, std::string model,
            std::string location, int year, double rate,
            double powerDrawMw, bool isOutOfOrder)
            : sensorID(sensorID), model(model), location(location),
            installationYear(year), samplingRateHz(rate),
            powerDrawMw(powerDrawMw), isOutOfOrder(isOutOfOrder) {}

        void setID(const std::string& id) { sensorID = id; }
        std::string getID() const { return sensorID; }

        void setModel(const std::string& m) { model = m; }
        std::string getModel() const { return model; }

        void setLocation(const std::string& l) { location = l; }
        std::string getLocation() const { return location; }

        void setInstallationYear(int year) { installationYear = year; }
        int getInstallationYear() const { return installationYear; }

        void setSamplingRateHz(double rate) { samplingRateHz = rate; }
        double getSamplingRateHz() const { return samplingRateHz; }

        void setPowerDraw(double p) { powerDrawMw = p; }
        double getPowerDraw() const { return powerDrawMw; }

        void setIsOutOfOrder(bool i) { isOutOfOrder = i; }
        bool getIsOutOfOrder() const { return isOutOfOrder; }

        void calibrate() const {
            if (isOutOfOrder) {
                std::cout << "Sensor " << sensorID
                        << " is out of order" << std::endl;
            }
            else {
                std::cout << "Calibrating Sensor " << sensorID
                        << " at " << samplingRateHz << " Hz"
                        << std::endl;
            }
        }

        virtual ~Sensor() = default;

        virtual std::string getType() const {
            return "Sensor";
        }

        virtual void printInfo() const {
            std::cout << "Sensor type: " << getType() << std::endl;
            std::cout << "Sensor id: " << getID() << std::endl;
            std::cout << "Model: " << getModel() << std::endl;
            std::cout << "Location: " << getLocation() << std::endl;
            std::cout << "Installed in: " << getInstallationYear() << std::endl;
            std::cout << "Sampling Rate: " << getSamplingRateHz() << " Hz" << std::endl;
            std::cout << "Power draw: " << getPowerDraw() << " mW" << std::endl;
            std::cout << (getIsOutOfOrder() ? "This sensor is out of order" : "This sensor is working") << std::endl;
        }
};


class TemperatureSensor : public Sensor {
    private:
        int measurementRange;

    public:
        TemperatureSensor(std::string id, std::string model,
                        std::string location, int year,
                        double rate, double power,
                        bool outOfOrder, int range)
                        : Sensor(id, model, location, year, rate, power, outOfOrder),
                        measurementRange(range) {}

        std::string getType() const override {
            return "TemperatureSensor";
        }

        void printInfo() const override {
            Sensor::printInfo();
            std::cout << "Measurement range: "
                    << measurementRange << " degrees" << std::endl;
        }
};


class HumiditySensor : public Sensor {
    private:
        int accuracyPercent;

    public:
        HumiditySensor(std::string id, std::string model,
                    std::string location, int year,
                    double rate, double power,
                    bool outOfOrder, int accuracy)
                    : Sensor(id, model, location, year, rate, power, outOfOrder),
                    accuracyPercent(accuracy) {}

        std::string getType() const override {
            return "HumiditySensor";
        }

        void printInfo() const override {
            Sensor::printInfo();
            std::cout << "Accuracy: " << accuracyPercent
                    << "%" << std::endl;
        }
};


class WindSensor : public Sensor {
    private:
        int accuracyPercent;

    public:
        WindSensor(std::string id, std::string model,
                std::string location, int year,
                double rate, double power,
                bool outOfOrder, int accuracy)
            : Sensor(id, model, location, year, rate, power, outOfOrder),
            accuracyPercent(accuracy) {}

        std::string getType() const override {
            return "WindSensor";
        }

        void printInfo() const override {
            Sensor::printInfo();
            std::cout << "Accuracy: " << accuracyPercent
                    << "%" << std::endl;
        }
};


class WeatherStation {
    private:
        std::string name;
        int MAX_SENSORS;
        std::vector<Sensor*> sensors;

    public:
        WeatherStation(std::string name, int maxSensor)
            : name(name), MAX_SENSORS(maxSensor) {}

        void listSensors() const {

            for (Sensor* sensor : sensors) {
                if (sensor != nullptr) {
                    sensor->printInfo();
                }
            }
        }

        bool addSensor(Sensor* s) {
            if (s == nullptr) {
                return false;
            }

            if (sensors.size() >= MAX_SENSORS) {
                std::cout << "Maximum number of sensors reached!"
                        << std::endl;
                return false;
            }

            for (Sensor* sensor : sensors) {
                if (sensor->getID() == s->getID()) {
                    std::cout << "Sensor already exists!"
                            << std::endl;
                    return false;
                }
            }

            sensors.push_back(s);
            return true;

        }

        int getSensorCount() const {
            return sensors.size();
        }

        
};


class KNN {
    protected:
    int k;

    public:
    KNN():k(0){}
    KNN(int k):k(k){}

    int getK() const{
        return k;        
    }

    std::vector<int> findNearestNeighbours(std::vector<Sensor*>& trainData, Sensor* target);
};



int main() {
    HumiditySensor s2("snr-002", "HumidityPro", "Lyon",2020, 50, 3, false, 95);

    WindSensor s1("snr-003", "WindMaster", "Marseille",2022, 80, 4, false, 98);

    WeatherStation A("Weather Station Paris", 5);

    A.addSensor(&s1);
    A.addSensor(&s2);

    A.listSensors();

}
