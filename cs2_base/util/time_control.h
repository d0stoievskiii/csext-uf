#pragma once


#include <chrono>

class TimeController {
	std::chrono::steady_clock::time_point last_active;
public:
	TimeController() {
		last_active = std::chrono::steady_clock::now();
	}

	inline bool time_control(float idle_time_ms, bool reset=true) {
		if (!(idle_time_ms > 0))
			return true;
		auto now = std::chrono::steady_clock::now();
		bool ret = std::chrono::duration<float, std::milli>(now - last_active).count() >= idle_time_ms;
		if (ret && reset)
			last_active = now;
		return ret;
	}
	template <typename T>
	inline float run_time_ms(T call) {
		auto start = std::chrono::steady_clock::now();
		call();
		auto end = std::chrono::steady_clock::now();
		return std::chrono::duration<float, std::milli>(end - start).count();
	}

	inline void set_time() {
		last_active = std::chrono::steady_clock::now();
	}
};

class Interpolator {
	std::chrono::steady_clock::time_point start;
	float duration;
	float start_val;
	float end_val;
	bool done;
public:
	Interpolator(float dur, float startval, float endval, std::chrono::steady_clock::time_point start_ = std::chrono::steady_clock::now()) {
		duration = dur;
		start_val = startval;
		end_val = endval;
		start = start_;
		done = (end_val != start_val) && duration > 0;
	}

	float eval(bool aim_bot = false) {
		if (done && !aim_bot)
			return end_val;
		auto now = std::chrono::steady_clock::now();
		float time_in = std::chrono::duration<float, std::milli>(now - start).count();
		if (time_in >= duration)
			done = true;
		return start_val + (time_in / duration)*(end_val-start_val);
	}

	bool is_done() {
		return done;
	}
};

class Trajectory2D {
	std::chrono::steady_clock::time_point start;
	Interpolator* x;
	Interpolator* y;
	Vec2 start_point;
	Vec2 end_point;

	Vec2 last_eval;
	float duration;
	bool done;
public:
	Trajectory2D(float dur, Vec2 startp, Vec2 endp) {
		start = std::chrono::steady_clock::now();
		//std::cout << dur << std::endl;
		start_point = startp;
		end_point = endp;
		duration = dur;
		x = new Interpolator(duration, start_point.x, end_point.x, start);
		y = new Interpolator(duration, start_point.y, end_point.y, start);
		done = false;
		last_eval = start_point;
	}

	~Trajectory2D() {
		delete x;
		delete y;
	}

	Vec2 eval() {
		Vec2 ret{ x->eval(true), y->eval(true) };
		Vec2 temp = ret;
		ret = ret - last_eval;
		last_eval = temp;
		//std::cout << "Eval <" << ret.x << ", " << ret.y << " >" << std::endl;
		return ret;
	}
};

typedef float(*solver)(float);

class Aimer {
	solver func;
	float space;
	float accel;
	float vel;
	bool done;
	
	std::chrono::steady_clock::time_point last_active;
public:
	Aimer(solver solv) {
		func = solv;
		space = 0;
		accel = 0;
		vel = 0;
		done = false;
		last_active = std::chrono::steady_clock::now();
	}

	~Aimer() = default;
private:
	void setSpace(float fraction_of_distance) {
		float nspace = (1.0f - fraction_of_distance)* (M_PI_F);
		if (nspace < space) {
			done = true;
		}
		space = nspace;
	}

	void setAccel() {
		float caccel = func(space);
		accel = (accel + caccel) / 2;
	}

	void setVel() {
		auto now = std::chrono::steady_clock::now();

		vel = vel + std::chrono::duration<float, std::milli>(now - last_active).count()* accel;
		last_active = now;
	}

public:
	float getVel(float fraction_of_distance) {
		if (fraction_of_distance < 0.1) {
			done = true;
			return 0;
		}
		setSpace(fraction_of_distance);
		setAccel();
		setVel();
		return vel;
	}

	void reset() {
		space = 0;
		accel = 0;
		vel = 0;
		done = false;
		last_active = std::chrono::steady_clock::now();
	}

	bool bDone() {
		return done;
	}

	void end() {
		done = true;
	}

};