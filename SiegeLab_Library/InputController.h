#pragma once
class InputController
{
public:
	struct InputSnapshot {
		bool key_a;
		bool key_d;
	};

	InputSnapshot capture();
};

