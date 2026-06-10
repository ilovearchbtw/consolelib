// A console color library example
// Liceinse is GNU GPL 3.0
// Autors: only me

#include "../include/console.h"

// Main
int main(int argc, char *argv[])
{
	LOG_INFO("Program started with %d arguments.", argc);
	LOG_WARN("Some warnings (not real warn)");
	console->log(LOG_LEVEL_INFO, "A message from console->log()...");

	console->noLoglevel = true;
	console->style.slowPrint = true;

	LOG_DEBUG("A debug message without loglevel with slow print");
	console->style.customColor = COLOR_MAGENTA;
	console->noLoglevel = false;

	LOG_INFO("A message with loglevel and new color");
	console->style.slowLogSpeed = 2;
	LOG_INFO("2x speed of slow print");

	console->style.customColor = COLOR_RESET_NULLPTR;
	LOG_ERROR("Test error, colors are resets to stock");

	LOG_DEBUG("Program argument values are:");
	console->noLoglevel = true;

	for(int i = 0; i < argc; i += 1)
	{
		LOG_DEBUG("%s", argv[i]);
	}

	console->noLoglevel = false;

	console->style.isColored = false;
	LOG_INFO("A not colored message");
	console->style.isColored = true;

	int newSpeed = console->style.slowLogSpeed / 2;
	console->style.slowLogSpeed = newSpeed;
	LOG_INFO("A Colored message. speed of printing: %d", newSpeed);

}
