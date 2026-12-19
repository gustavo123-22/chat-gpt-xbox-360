#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "xsdk/gpu.h"
#include "xsdk/kernel.h"
#include "xsdk/log.h"
#include "xsdk/present.h"
#include "xsdk/text.h"

#define SCREEN_BUFFERS 2
#define SWAP_INTERVAL 1
#define PRESENT_TIMEOUT_MS 5000
#define INPUT_CAPACITY 401

static const char *const key_rows[3] = {
    "1234567890",
    "QWERTYUIOP",
    "ASDFGHJKL-"
};
static const char *const bottom_row[10] = {
    "Z", "X", "C", "V", "B", "N", "M", "SPACE", "DEL", "SEND"
};

static char input_text[INPUT_CAPACITY];
static char last_user_message[INPUT_CAPACITY];
static unsigned int conversation_count = 1;
static unsigned int selected_key;
static bool projects_section;

static bool pressed(uint16_t now, uint16_t previous, uint16_t mask)
{
    return (now & mask) != 0 && (previous & mask) == 0;
}

static void erase_last_character(void)
{
    size_t length = strlen(input_text);
    if (length > 0)
        input_text[length - 1] = '\0';
}

static void append_character(char value)
{
    size_t length = strlen(input_text);
    if (length + 1 < sizeof input_text) {
        input_text[length] = value;
        input_text[length + 1] = '\0';
    }
}

static void send_local_message(void)
{
    if (input_text[0] == '\0')
        return;
    (void)snprintf(last_user_message, sizeof last_user_message, "%s", input_text);
    input_text[0] = '\0';
}

static void select_keyboard_key(void)
{
    unsigned int row = selected_key / 10;
    unsigned int column = selected_key % 10;
    if (row < 3) {
        append_character(key_rows[row][column]);
    } else if (column < 7) {
        append_character("ZXCVBNM"[column]);
    } else if (column == 7) {
        append_character(' ');
    } else if (column == 8) {
        erase_last_character();
    } else {
        send_local_message();
    }
}

static void handle_input(void)
{
    static uint16_t previous_buttons;
    INPUT_STATE state = {0};
    uint16_t buttons = 0;
    if (XamInputGetState(0, 0, &state) == STATUS_SUCCESS)
        buttons = state.gamepad.buttons;

    if (pressed(buttons, previous_buttons, INPUT_GAMEPAD_DPAD_UP))
        selected_key = (selected_key + 30) % 40;
    if (pressed(buttons, previous_buttons, INPUT_GAMEPAD_DPAD_DOWN))
        selected_key = (selected_key + 10) % 40;
    if (pressed(buttons, previous_buttons, INPUT_GAMEPAD_DPAD_LEFT))
        selected_key = (selected_key / 10) * 10 + ((selected_key + 9) % 10);
    if (pressed(buttons, previous_buttons, INPUT_GAMEPAD_DPAD_RIGHT))
        selected_key = (selected_key / 10) * 10 + ((selected_key + 1) % 10);
    if (pressed(buttons, previous_buttons, INPUT_GAMEPAD_A))
        select_keyboard_key();
    if (pressed(buttons, previous_buttons, INPUT_GAMEPAD_B))
        erase_last_character();
    if (pressed(buttons, previous_buttons, INPUT_GAMEPAD_X))
        projects_section = !projects_section;
    if (pressed(buttons, previous_buttons, INPUT_GAMEPAD_Y)) {
        ++conversation_count;
        last_user_message[0] = '\0';
        projects_section = false;
    }
    if (pressed(buttons, previous_buttons, INPUT_GAMEPAD_START))
        send_local_message();
    if (pressed(buttons, previous_buttons, INPUT_GAMEPAD_BACK))
        input_text[0] = '\0';

    previous_buttons = buttons;
}

static void append_text(char *destination, size_t capacity, const char *text)
{
    size_t used = strlen(destination);
    size_t available = capacity > used ? capacity - used - 1 : 0;
    size_t amount = strlen(text);
    if (amount > available)
        amount = available;
    if (amount > 0) {
        memcpy(destination + used, text, amount);
        destination[used + amount] = '\0';
    }
}

static void draw_keyboard_row(uint32_t row, int32_t y)
{
    char line[160] = "";
    char token[20];
    for (uint32_t column = 0; column < 10; ++column) {
        const char *key = row < 3 ? NULL : bottom_row[column];
        char letter[2] = { '\0', '\0' };
        if (row < 3) {
            letter[0] = key_rows[row][column];
            key = letter;
        }
        if (selected_key == row * 10 + column)
            (void)snprintf(token, sizeof token, "[%s] ", key);
        else
            (void)snprintf(token, sizeof token, " %s  ", key);
        append_text(line, sizeof line, token);
    }
    xsdk_text_draw(32, y, 1, 0xFFE7EBF0, line);
}

static void draw_screen(uint32_t width, uint32_t height)
{
    uint32_t address = 0;
    NTSTATUS status = xsdk_present_begin(&address, PRESENT_TIMEOUT_MS);
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("chatgpt360: xsdk_present_begin failed: 0x%08X", (unsigned)status);
        return;
    }

    xsdk_gpu_set_target(width, height);
    if (width < 1000 || height < 650) {
        char line[80];
        xsdk_text_draw(32, 20, 1, 0xFF74D6A0, "CHAT GPT  |  XBOX 360  -  DEMO LOCAL");
        xsdk_text_draw(32, 52, 1, 0xFF74D6A0, projects_section ? "[ PROJETOS ]" : "[ CONVERSAS ]");
        if (last_user_message[0] != '\0') {
            (void)snprintf(line, sizeof line, "Voce: %.48s", last_user_message);
            xsdk_text_draw(32, 86, 1, 0xFFE7EBF0, line);
        }
        xsdk_text_draw(32, 116, 1, 0xFFAEB8C5, "Demo local: sem conexao com IA.");
        const size_t length = strlen(input_text);
        const char *tail = input_text + (length > 48 ? length - 48 : 0);
        (void)snprintf(line, sizeof line, "Mensagem: %.48s_", tail);
        xsdk_text_draw(32, 188, 1, 0xFFE7EBF0, line);
        xsdk_text_draw(32, 220, 1, 0xFF74D6A0, "TECLADO VIRTUAL");
        for (uint32_t row = 0; row < 4; ++row)
            draw_keyboard_row(row, (int32_t)(250 + row * 25));
        xsdk_text_draw(32, 376, 1, 0xFFAEB8C5, "D-pad: mover  A: selecionar  B: apagar");
        xsdk_text_draw(32, 402, 1, 0xFFAEB8C5, "Start: enviar  Back: limpar  X/Y: menu");
        xsdk_gpu_resolve(address, width, height, 0xFF121419);
        xsdk_present_end();
        return;
    }
    xsdk_text_draw(32, 22, 2, 0xFF74D6A0, "CHAT GPT  |  XBOX 360");
    xsdk_text_draw(32, 78, 1, 0xFFAEB8C5, "Projeto homebrew - interface demonstrativa");
    xsdk_text_draw(32, 120, 1, 0xFF74D6A0, projects_section ? "[ PROJETOS ]" : "[ CONVERSAS ]");
    xsdk_text_draw(32, 154, 1, 0xFFE7EBF0, "Conversas locais");
    xsdk_text_draw(32, 184, 1, 0xFFAEB8C5, "Historico em memoria");
    xsdk_text_draw(32, 214, 1, 0xFFAEB8C5, "X: trocar secao");
    xsdk_text_draw(32, 244, 1, 0xFFAEB8C5, "Y: nova conversa");

    xsdk_text_draw(320, 120, 1, 0xFF74D6A0, "CONVERSA");
    if (last_user_message[0] != '\0') {
        char user_line[128];
        (void)snprintf(user_line, sizeof user_line, "Voce: %.105s", last_user_message);
        xsdk_text_draw(320, 170, 1, 0xFFE7EBF0, user_line);
        xsdk_text_draw(320, 205, 1, 0xFFAEB8C5, "Resposta local: conecte um backend para respostas de IA.");
    } else {
        xsdk_text_draw(320, 170, 1, 0xFFAEB8C5, "Digite uma mensagem no teclado virtual abaixo.");
    }

    size_t input_length = strlen(input_text);
    const char *input_display = input_text;
    if (input_length > 105)
        input_display += input_length - 105;
    char input_line[128];
    (void)snprintf(input_line, sizeof input_line, "Mensagem: %.105s_", input_display);
    xsdk_text_draw(32, 485, 1, 0xFFE7EBF0, input_line);
    xsdk_text_draw(32, 520, 1, 0xFF74D6A0, "TECLADO VIRTUAL");
    for (uint32_t row = 0; row < 4; ++row)
        draw_keyboard_row(row, (int32_t)(548 + row * 25));
    xsdk_text_draw(32, 665, 1, 0xFFAEB8C5, "D-pad mover | A selecionar | B apagar | Start enviar | Back limpar");
    xsdk_text_draw(32, 690, 1, 0xFF778392, "Demo local; este build ainda nao chama o servico de IA.");

    xsdk_gpu_resolve(address, width, height, 0xFF121419);
    xsdk_present_end();
}

int main(void)
{
    xsdk_log_write("chatgpt360: iniciando interface demonstrativa");
    NTSTATUS status = xsdk_gpu_open();
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("chatgpt360: xsdk_gpu_open falhou: 0x%08X", (unsigned)status);
        return 1;
    }

    uint32_t width = 0;
    uint32_t height = 0;
    status = xsdk_present_open(XSDK_DISPLAY_720P, SCREEN_BUFFERS, SWAP_INTERVAL, &width, &height);
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("chatgpt360: xsdk_present_open falhou: 0x%08X", (unsigned)status);
        (void)xsdk_gpu_close();
        return 1;
    }

    status = xsdk_text_open();
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("chatgpt360: xsdk_text_open falhou: 0x%08X", (unsigned)status);
        xsdk_present_close();
        (void)xsdk_gpu_close();
        return 1;
    }

    xsdk_log_write("chatgpt360: tela %ux%u; conversa local %u", (unsigned)width, (unsigned)height,
        conversation_count);
    for (;;) {
        handle_input();
        draw_screen(width, height);
    }
}
