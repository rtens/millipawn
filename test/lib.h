#pragma once

#include <functional>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Test {
	const char* name;
	void (*function)();
};

inline vector<Test>& tests() {
	static vector<Test> tests;
	return tests;
}

struct Register {
	Register(const char* name, void (*function)()) {
		tests().push_back({name, function});
	}
};

inline void should(const string actual, const string expected, const char* file,
									 int line) {
	if (actual != expected) {
		throw string(file) + ":" + to_string(line) + "\n+ got " + actual +
				"\n- not " + expected;
	}
}

inline void should(int actual, int expected, const char* file, int line) {
	should(to_string(actual), to_string(expected), file, line);
}

inline int run(const Test& test) {
	try {
		test.function();
		cout << '.';
		return 0;

	} catch (const string& e) {
		cout << endl << "X " << test.name << endl << "  " << e << endl;
		return 1;
	}
}

inline int runAll() {
	int failures = 0;

	for (const auto& test : tests()) {
		failures += run(test);
	}
	cout << endl << endl;

	return failures;
}

inline int runOnly(string name) {
	int failures = 0;

	for (const auto& test : tests()) {
		if (string(test.name) != name) continue;
		failures += run(test);
	}
	cout << endl << endl;

	return failures;
}

#define it(name)                                \
	static void name();                           \
	static Register register_##name(#name, name); \
	static void name()

#define eq(actual, expected) should(actual, expected, __FILE__, __LINE__);
