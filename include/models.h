#pragma once
#include <string>
#include <vector>
struct Message { std::string role; std::string content; };
struct Conversation { std::string id; std::string title; std::vector<Message> messages; };
struct ProjectItem { std::string id; std::string name; };
