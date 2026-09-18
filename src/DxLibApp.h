#pragma once

class DxLibApp {
public:

	DxLibApp();
	~DxLibApp();
	DxLibApp(const DxLibApp&) = delete;
	DxLibApp& operator = (const DxLibApp&) = delete;
	bool IsValid() const { return initialized; }

private:

	bool initialized = false;
};
