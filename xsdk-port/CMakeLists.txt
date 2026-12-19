cmake_minimum_required(VERSION 3.25)
project(chatgpt360 C)

add_executable(chatgpt360 main.c)
set_target_properties(chatgpt360 PROPERTIES C_STANDARD 17 C_EXTENSIONS ON)
target_compile_options(chatgpt360 PRIVATE -Wall -Wextra -Werror)
xsdk_add_xex(chatgpt360 TITLE_ID 0x43504754 NAME "Chat GPT Xbox 360" VERSION 1.0.0.0)
