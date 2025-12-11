#include "Subject.h"
#include "Wrapper.h"
#include "Engine.h"
#include <iostream>

int main() {
    Subject subj;

    // Создаём обёртку для метода f3 с двумя параметрами
    Wrapper wrapper(&subj, &Subject::f3, {{"arg1", 0}, {"arg2", 0}});
    
    Engine engine;
    engine.register_command(&wrapper, "command1");
    
    // Выполняем команду с конкретными значениями
    std::cout << "\nExecuting command1 with args: arg1=4, arg2=5" << std::endl;
    int result = engine.execute("command1", {{"arg1", 4}, {"arg2", 5}});
    std::cout << "Result: " << result << std::endl;

    Wrapper wrapper2(&subj, &Subject::f2, {{"value", 10}});
    engine.register_command(&wrapper2, "command2");
    
    std::cout << "\nExecuting command2 with args: value=7" << std::endl;
    result = engine.execute("command2", {{"value", 7}});
    std::cout << "Result: " << result << std::endl;
    
    // Тестирование ошибки - несуществующая команда
    std::cout << "\nTrying to execute non-existent command..." << std::endl;
    result = engine.execute("unknown_command", {});
    
    std::cout << "\n=== Program completed successfully ===" << std::endl;
    return 0;
}