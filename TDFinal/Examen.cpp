
#include <iostream>
#include <string>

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

        void setModel(const std::string& newmodel) { model = newmodel; }
        std::string getModel() const { return model; }

        void setLocation(const std::string& newlocation) {
            location = newlocation;
        }
        std::string getLocation() const { return location; }

        void setInstallationYear(int year) {
            installationYear = year;
        }
        int getInstallationYear() const { return installationYear; }

        void setSamplingRateHz(double rate) {
            samplingRateHz = rate;
        }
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
        TemperatureSensor(std::string id, std::string model, std::string location, int year, double rate, double power, bool outOfOrder, int range): Sensor(id, model, location, year, rate, power, outOfOrder),measurementRange(range) {}

        std::string getType() const override {return "TemperatureSensor";}

        void printInfo() const override {Sensor::printInfo();}
};


class HumiditySensor: public Sensor{
    private:
    int accuracyPercent;

    private:

    
    std::string getType() const override {return "HumiditySensor";}

    void printInfo() const override {Sensor::printInfo();}

};


class WindSensor: public Sensor{
    private:
    int accuracyPercent;

    private:

    
    std::string getType() const override {return "WindSensor";}

    void printInfo() const override {Sensor::printInfo();}

};


class WeatherStation{
    private:
    std::string name;
    static int MAX_SENSORS;
    std::vector<Sensor*> sensors;

    public:

    WeatherStation(std::string name, int maxSensor, std::vector<Sensor*> sensors)

    void listSensors(){
        for(Sensor* sensor : sensors){
            std::cout << sensor.getID() << std::endl
        }
    }

    void addSensor(Sensor s){
        for(Sensor* sensor : sensors){
            if(sensor == s){
                break;
            }
        }
        sensors.emplace_back(s)
    }
}



int main() {
    TemperatureSensor s("snr-001", "ultrason", "Paris", 2005, 100, 5, false, 150);
    TemperatureSensor s("snr-001", "ultrason", "Paris", 2005, 100, 5, false, 150);
    WeatherStation A = WeatherStation()

    s.printInfo();

}
