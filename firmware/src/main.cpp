#include <Arduino.h>

#include "core/Application.h"

pocketops::core::Application application;

void setup() { application.begin(); }

void loop() { application.update(); }
