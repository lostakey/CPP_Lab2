#ifndef WRAPPER_H
#define WRAPPER_H

#include <functional>
#include <vector>
#include <string>
#include <memory>
#include <tuple>
#include <utility>

class Subject;

// Вспомогательный шаблонный класс
template<typename Ret, typename... Args>
class MethodWrapper {
public:
    using MethodPtr = Ret (Subject::*)(Args...);
    
    MethodWrapper(Subject* obj, MethodPtr method, std::vector<std::pair<std::string, int>> defaultArgs)
        : obj_(obj), method_(method), defaultArgs_(std::move(defaultArgs)) {}
    
    Ret execute(const std::vector<std::pair<std::string, int>>& args) {
        return executeImpl(args, std::index_sequence_for<Args...>{});
    }
    
private:
    Subject* obj_;
    MethodPtr method_;
    std::vector<std::pair<std::string, int>> defaultArgs_;
    
    template<size_t... Is>
    Ret executeImpl(const std::vector<std::pair<std::string, int>>& args, std::index_sequence<Is...>) {
        auto argValues = std::make_tuple(getArg<Is>(args)...);
        return (obj_->*method_)(std::get<Is>(argValues)...);
    }
    
    template<size_t I>
    typename std::tuple_element<I, std::tuple<Args...>>::type 
    getArg(const std::vector<std::pair<std::string, int>>& args) {
        using ArgType = typename std::tuple_element<I, std::tuple<Args...>>::type;

        if (I < args.size()) {
            return static_cast<ArgType>(args[I].second);
        }
        else if (I < defaultArgs_.size()) {
            return static_cast<ArgType>(defaultArgs_[I].second);
        }
        else {
            return ArgType{};
        }
    }
};

class Wrapper {
public:
    template<typename Ret, typename... Args>
    Wrapper(Subject* obj, Ret (Subject::*method)(Args...), 
            std::vector<std::pair<std::string, int>> defaultArgs = {}) {
        // Используем shared_ptr для копируемости
        auto wrapper = std::make_shared<MethodWrapper<Ret, Args...>>(obj, method, std::move(defaultArgs));
        func_ = [wrapper](const std::vector<std::pair<std::string, int>>& args) -> int {
            return wrapper->execute(args);
        };
    }

    int execute(const std::vector<std::pair<std::string, int>>& args) {
        return func_(args);
    }
    
private:
    std::function<int(const std::vector<std::pair<std::string, int>>&)> func_;
};

#endif // WRAPPER_H