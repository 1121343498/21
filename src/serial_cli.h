#ifndef SERIAL_CLI_H
#define SERIAL_CLI_H
#include <Arduino.h>
#include "dev/touch.h"
#include "umeko_log.h"
// ...existing code...

// 声明 caltouch 命令的处理函数
void serial_cli_loop(){
    String command = "";
    if (Serial.available()) {
        command = Serial.readStringUntil('\n');
        command.trim();
        if (command == "caltouch") {
            xtouch_touch_cal_setup(true);
        } else if (command == "help" || command == "h") {
            Serial.println("Available commands:");
            Serial.println("  caltouch - Start touch calibration");
            Serial.println("  help, h  - Show this help message");
        } else {
            Serial.println("Unknown command: " + command);
            Serial.println("Type 'help' or 'h' for a list of available commands.");
        }
    }
}

void print_logo() {
    Serial.print("\033[31m");
    Serial.println("                     __             __      __     ");
    Serial.println(" /\\ /\\ _ __ ___   ___| | _____     / /  __ _| |__  ");
    Serial.println("/ / \\ \\ '_ ` _ \\ / _ \\ |/ / _ \\   / /  / _` | '_ \\ ");
    Serial.println("\\ \\_/ / | | | | |  __/   < (_) | / /__| (_| | |_) |");
    Serial.println(" \\___/|_| |_| |_|\\___|_|\\_\\___/  \\____/\\__,_|_.__/ ");
    Serial.println("                                                    ");
    Serial.print("\033[0m");
}

void init_print(){
    Serial.begin(115200);
    Serial.setTimeout(0);
    print_logo();
    logln("[SYSTEM] UMEKO CLI Initialized");
}

#endif // SERIAL_CLI_H
