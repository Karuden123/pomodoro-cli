#include <iostream>
#include <chrono>
#include <thread>
#include <string>
#include <iomanip>
#include <windows.h>
#include <fstream>

void runTimer(int totalSeconds, const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl;
    for (int i = totalSeconds; i > 0; i--) {
        int minutes = i / 60;
        int seconds = i % 60;

        std::cout << "\rОсталось: "
                << std::setfill('0') << std::setw(2) << minutes << ":"
                << std::setfill('0') << std::setw(2) << seconds
                << " " << std::flush;

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    std::cout << "\nВремя вышло!" << std::endl;
    Beep(1000, 500); 
}

void logSession(const std::string& sessionName) {
    
    std::ofstream logFile("pomodoro_log.txt", std::ios::app);

    
    if (!logFile.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл для записи!" << std::endl;
        return;
    }

    
    logFile << "[LOG] Сессия завершена: " << sessionName << std::endl;

    
}



int main() {
    SetConsoleOutputCP(CP_UTF8);

    constexpr int WORK_TIME = 5;   
    constexpr int BREAK_TIME = 3;  

    runTimer(WORK_TIME, "РАБОЧИЙ ПЕРИОД");
    logSession("РАБОЧИЙ ПЕРИОД");
    std::cout << "\nНажмите Enter, чтобы начать перерыв...";
    std::cin.get(); 

    runTimer(BREAK_TIME, "ПЕРЕРЫВ");
    logSession("ПЕРЕРЫВ");
    return 0;
}
