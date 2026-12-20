#include <iostream>
#include "pico/stdlib.h"

using namespace std;

class LED {
private:
    unsigned int pin;

public:
    LED(unsigned int p) : pin(p) {
        gpio_init(pin);
        gpio_set_dir(pin, GPIO_OUT);
        setState(false);
    }

    void setState(bool state) {
        gpio_put(pin, state);
    }

    bool getState() {
        return gpio_get(pin);
    }

    void toggle() {
        setState(!getState());
    }
};
enum ButtonState { DOWN = 0, UP = 1 };

class BUTTON {
private:
    unsigned int pin;
    ButtonState previous;
    bool just_pressed = false;

public:
    BUTTON(unsigned int p) : pin(p) {
        gpio_init(pin);
        gpio_set_dir(pin, GPIO_IN);
        gpio_pull_up(pin);

        previous = (ButtonState)gpio_get(pin);
    }

    void update() {
        ButtonState current =
            (ButtonState)gpio_get(pin);

        just_pressed =
            (previous == UP && current == DOWN);

        previous = current;
    }

    bool justPressed() {
        return just_pressed;
    }
};
class TIMER {
private:
    uint64_t startTime;
    unsigned int duration;

public:
    void start(unsigned int ms) {
        duration = ms;
        startTime = time_us_64() / 1000;
    }

    bool expired() {
        return (time_us_64() / 1000 - startTime)
               >= duration;
    }
};
enum SystemState {
    IDLE,
    REQUESTED,
    OVERDUE
};
class ServiceController {
private:
    BUTTON resetBtn{16};
    BUTTON waiterBtn{17};
    BUTTON billBtn{18};
    BUTTON waterBtn{19};

    LED greenLED{2};
    LED yellowLED{3};
    LED redLED{4};

    TIMER requestTimer;
    TIMER blinkTimer;

    SystemState state = IDLE;

public:
    ServiceController() {
        reset();
    }

    void reset() {
        state = IDLE;

        greenLED.setState(true);
        yellowLED.setState(false);
        redLED.setState(false);

        cout << "System ready." << endl;
    }

    void requestService(const char* service) {
        state = REQUESTED;

        greenLED.setState(false);
        yellowLED.setState(true);
        redLED.setState(false);

        requestTimer.start(30000);

        cout << "Table 01: " << service << endl;
        cout << "State: REQUESTED" << endl;
    }

    void update() {
        resetBtn.update();
        waiterBtn.update();
        billBtn.update();
        waterBtn.update();

        if (resetBtn.justPressed()) {
            reset();
            return;
        }

        switch (state) {

            case IDLE:
                if (waiterBtn.justPressed()) {
                    requestService("Waiter requested");
                }
                else if (billBtn.justPressed()) {
                    requestService("Bill requested");
                }
                else if (waterBtn.justPressed()) {
                    requestService("Water requested");
                }
                break;

            case REQUESTED:
                if (requestTimer.expired()) {
                    state = OVERDUE;

                    yellowLED.setState(false);
                    redLED.setState(true);

                    blinkTimer.start(500);

                    cout << "State: OVERDUE" << endl;
                    cout << "Warning: Request overdue!"
                         << endl;
                }
                break;

            case OVERDUE:
                if (blinkTimer.expired()) {
                    redLED.toggle();
                    blinkTimer.start(500);
                }
                break;
        }
    }
};
int main() {
    stdio_init_all();
    sleep_ms(2000);

    cout << "Smart Table Service System" << endl;

    ServiceController controller;

    while (true) {
        controller.update();
        sleep_ms(1);
    }

    return 0;
}