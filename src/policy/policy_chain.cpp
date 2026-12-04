// src/policy/policy_chain.cpp — YOU IMPLEMENT. Spec §5.3.

#include "policy/policy_chain.h"

#include <utility>

bool PolicyChain::add(std::unique_ptr<Policy> child) {
if(child == nullptr){ //reject null pointer
    return false;
}
else{
children_.push_back(std::move(child)); //transfer ownership of policies into vector
return true;
}
}

std::size_t PolicyChain::size() const noexcept { return children_.size(); }

Decision PolicyChain::evaluate(const CommandRequest& req) {
if(children_.empty()){ //reject if chain is empty
    return Decision::deny("empty node", name());
}
else{
    bool found_ask = false;
    Decision first_ask = Decision::allow("All policies allow", name()); //remember the first ask
    for (const auto& child : children_) { //loop through each child policy
        Decision result = child->evaluate(req); //go through each childs decision
        if(result.kind == Decision::Kind::Deny){ //if denied, return result
            return result;
        }
        else if(result.kind == Decision::Kind::Ask && !found_ask){ //if ask and not encountered yet, store first ask decision and set found an ask to true
            first_ask = result;
            found_ask = true;
        }
    }
    if(found_ask){ //if ask decision, return said decision
        return first_ask;
    }
    else{ //otherwise, return allowed decision
        return Decision::allow("All policies allow", name());
    }
}
}
