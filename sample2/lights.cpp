#include "lights.h"

TrafficLight::TrafficLight(int maxPower) : state(maxPower), timer(0) {

}

void TrafficLight::setState(int nstate, int d) {
	for (int i = 0; i < state.GetMaxPower(); i++) {
		state.DelElem(i);
	}

	state.InsElem(nstate);

	timer = d;
}

bool TrafficLight::isState(int nstate) const {
	return state.IsMember(nstate);
}

void TrafficLight::update() {
	if (timer > 0) {
		timer--;
	}
}

bool TrafficLight::shouldChange() {
	return timer <= 0;
}



void CarLight::show() const {
	cout << "C: ";
	if (isState(RED)) cout << "RED";
	else if (isState(YELLOW)) cout << "YELLOW";
	else if (isState(GREEN)) cout << "GREEN";
	cout << " (timer: " << timer << ")" << endl;
}

CarLight::CarLight() : TrafficLight(5) {
	setState(RED, RED_TIME);
}

void CarLight::changeState(TrafficLight* other) {
	if (isState(RED) && shouldChange()) {
		cout << "C: Red -> Green (10 sec)" << endl;
		setState(GREEN, 10);
		other->setState(P_RED, 10);
	}
	else if (isState(GREEN) && shouldChange()) {
		cout << "C: Green -> Yellow (5 sec)" << endl;
		setState(YELLOW, 5);
		other->setState(P_RED, 5);
	}
	else if (isState(YELLOW) && shouldChange()) {
		cout << "C: Yellow -> Red (15 sec)" << endl;
		setState(RED, 15);
		other->setState(P_GREEN, 10);
	}

}


PedestrianLight::PedestrianLight() : TrafficLight(5) {
	setState(P_RED, RED_TIME);
}

void PedestrianLight::show() const {
	cout << "P: ";
	if (isState(P_RED)) cout << "RED";
	else if (isState(P_GREEN)) cout << "GREEN";
	cout << " (timer: " << timer << ")" << endl;
}
void PedestrianLight::changeState(TrafficLight* other) {
}


Intersection::Intersection() : carlight(), pedestrianlight() {}

void Intersection::run(int seconds) {
	for (int i = 0; i < seconds; i++) {
		cout << "Second " << i << ": ";
		carlight.show();
		pedestrianlight.show();
		carlight.update();
		pedestrianlight.update();

		if (carlight.shouldChange()) {
			carlight.changeState(&pedestrianlight);
		}
	}
}