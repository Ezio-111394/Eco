#pragma once

class animal
{
public:
	animal();
	void setLife();
	void getLife();
	void setSpeed();
	void getSpeed();
private:
    int life=0;
	int speed=0;
};
