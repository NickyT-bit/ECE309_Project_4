// src/policy/policies.cpp — YOU IMPLEMENT. Spec §5.2.

#include "policy/policies.h"

#include <utility>

AllowlistPolicy::AllowlistPolicy(const std::vector<std::string>& programs) {
for (const std::string& word : programs) { //insert every word from programs into programs_
    programs_.insert(word);
}
}

Decision AllowlistPolicy::evaluate(const CommandRequest& req) {
bool exist = programs_.count(req.program) > 0; //checks if program exists and returns based on that
if(exist){
    return Decision::allow("Program allowed", name());
}
else {
    return Decision::deny("Program not allowed", name());
}
}

ArgumentPatternPolicy::ArgumentPatternPolicy(std::vector<std::string> patterns)
    : patterns_(std::move(patterns)) {}

Decision ArgumentPatternPolicy::evaluate(const CommandRequest& req) {
    std::string line = req.command_line(); //store command as string
    for (const std::string& pattern : patterns_) {
        if (pattern.empty()) {
        continue;
        }
        if(line.find(pattern) != std::string::npos){ //checks if pattern appears in command; deny if it does
         return Decision::deny("forbidden character pattern", name()); 
        }
    }
    return Decision::allow("no forbidden character pattern", name()); //return if none of patterns appear
}

ConfirmPolicy::ConfirmPolicy(const std::vector<std::string>& programs) {
for (const std::string& word : programs) { //insert every word from programs into programs_
    programs_.insert(word);
}
}


Decision ConfirmPolicy::evaluate(const CommandRequest& req) {
bool exist = programs_.count(req.program) > 0; //checks if program exists and returns based on that
if(exist){
    return Decision::ask("confirmation required", name());
}
else {
    return Decision::allow("confirmation not required", name());
}
}

RateLimitPolicy::RateLimitPolicy(std::size_t max_commands, double window_seconds, const Clock& clock)
    : max_(max_commands), window_(window_seconds), clock_(clock) {}

Decision RateLimitPolicy::evaluate(const CommandRequest& req) {
(void)req; //only care about when its requested
double now = clock_.now_seconds(); //get current time
while(!times_.empty() && now - times_.front() >= window_) { //removes timestamps not in the window
    times_.pop();
}
if(times_.size() >= max_){ //checks if max number of allowed commands
    return Decision::deny("too many commands in quick succession", name());
}
else{
    times_.push(now);
    return Decision::allow("successful command", name());
    }
}

std::size_t RateLimitPolicy::tracked() const noexcept { return times_.size(); }
