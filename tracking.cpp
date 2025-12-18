#include <bits/stdc++.h>
using namespace std;


class Logger {
public:
    static void log(const string& message) {
        cout << "[LOG] " << message << endl;
    }
};


enum class SystemState {
    IDLE,
    ACTIVE,
    ERROR
};

class StateMachine {
private:
    SystemState currentState;

public:
    StateMachine() : currentState(SystemState::IDLE) {}

    void transition(int input) {
        if (input == 1)
            currentState = SystemState::ACTIVE;
        else if (input == 0)
            currentState = SystemState::ERROR;
        else if (input == 2)
            currentState = SystemState::IDLE;
        else {
            Logger::log("Invalid state transition input");
            return;
        }

        Logger::log("System State: " + getStateName());
    }

    bool isActive() const {
        return currentState == SystemState::ACTIVE;
    }

    string getStateName() const {
        switch (currentState) {
            case SystemState::IDLE: return "IDLE";
            case SystemState::ACTIVE: return "ACTIVE";
            case SystemState::ERROR: return "ERROR";
        }
        return "UNKNOWN";
    }
};


class Trackable {
public:
    virtual void updatePosition(double dx, double dy) = 0;
    virtual double getDistance() const = 0;
    virtual void print() const = 0;
    virtual ~Trackable() {}   
};


class Target : public Trackable {
private:
    int id;
    double x, y;

public:
    Target(int id, double x, double y)
        : id(id), x(x), y(y) {}

    void updatePosition(double dx, double dy) override {
        x += dx;
        y += dy;
    }

    double getDistance() const override {
        return sqrt(x * x + y * y);
    }

    void print() const override {
        cout << "Target ID: " << id
             << " | Position: (" << x << ", " << y << ")"
             << " | Distance from origin: " << getDistance()
             << endl;
    }
};


class Tracker {
private:
    vector<unique_ptr<Trackable>> objects;

public:
    void addObject(unique_ptr<Trackable> obj) {
        objects.push_back(move(obj));
        Logger::log("Trackable object added");
    }

    void updateAll(double dx, double dy) {
        for (auto& obj : objects) {
            obj->updatePosition(dx, dy);
        }
        Logger::log("All targets updated");
    }

    void monitor() const {
        for (const auto& obj : objects) {
            obj->print();

            if (obj->getDistance() > 1000) {
                Logger::log("Anomaly detected: Target out of range");
            }
        }
    }
};


int main() {
    Logger::log("System Initializing...");

    StateMachine sm;
    Tracker tracker;

    
    sm.transition(1);

    if (sm.isActive()) {
        tracker.addObject(make_unique<Target>(1, 100, 200));
        tracker.addObject(make_unique<Target>(2, 300, 400));

        tracker.updateAll(50, -20);
        tracker.monitor();
    }

    
    sm.transition(0);  
    sm.transition(2);  

    Logger::log("System Shutdown");

    return 0;
}
