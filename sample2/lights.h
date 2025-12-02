#pragma once
#include "tbitfield.h"
#include "tset.h"
#include <iostream>
#include <string>

class TrafficLight {
protected:
	TSet state;
	int timer;
public:
	enum LightState {
		RED = 0,
		YELLOW = 1,
		GREEN = 2,
		P_RED = 3,
		P_GREEN = 4
	};

	TrafficLight(int maxPower);
	virtual ~TrafficLight() {}

	virtual void setState(int state, int duration); // устанавливаем состо€ние
	virtual bool isState(int state) const; // провер€ем состо€ние
	virtual void update(); // уменьшаем таймер
	virtual bool shouldChange(); // провер€ем нужно ли мен€ть состо€ние
	virtual void changeState(TrafficLight* other = nullptr) = 0;  // мен€ем состо€ние 
	virtual void show() const = 0; // показываем состо€ние

	// √еттеры
	int getTimer() const { return timer; }

};


class CarLight : public TrafficLight {
public:
	int RED_TIME = 10;
	int GREEN_TIME = 10;
	int YELLOW_TIME = 5;

	CarLight();
	void changeState(TrafficLight* other = nullptr) override;
	void show() const override;
};

class PedestrianLight : public TrafficLight {
public:
	int RED_TIME = 10;
	int GREEN_TIME = 10;

	PedestrianLight();
	void changeState(TrafficLight* other = nullptr)override;
	void show() const override;
};

class Intersection {
private:
	CarLight carlight;
	PedestrianLight pedestrianlight;

public:
	Intersection();
	void run(int seconds = 10);
};