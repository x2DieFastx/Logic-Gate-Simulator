#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <cmath>
#include "raylib.h"

using namespace std;

bool AND(bool i1, bool i2) {
    if (i1 == true && i2 == true) {
        return true;
    }
    else {
        return false;
    }
}

bool OR(bool i1, bool i2) {
    if (i1 == true || i2 == true) {
        return true;
    }
    else {
        return false;
    }
}

bool NOT(bool i) {
    if (i == true) {
        return false;
    }
    else {
        return true;
    }
}

bool XOR(bool i1, bool i2) {
    if (i1 == i2) {
        return false;
    }
    else {
        return true;
    }
}

bool NAND(bool i1, bool i2) {
    if (i1 == true && i2 == true) {
        return false;
    }
    else {
        return true;
    }
}

bool NOR(bool i1, bool i2) {
    if (i1 == false && i2 == false) {
        return true;
    }
    else {
        return false;
    }
}

bool XNOR(bool i1, bool i2) {
    if (i1 == i2) {
        return true;
    }
    else {
        return false;
    }
}

struct Component {
    int id;
    string type;
    int source_a;
    int source_b;
    bool output;
    int x;
    int y;
};

vector<Component> components = {};

string to_upper(string text) {
    for (int i = 0; i < text.length(); i++) {
        text[i] = toupper(text[i]);
    }
    return text;
}

bool is_valid_type(string type) {
    if (type == "SWITCH" || type == "LAMP" || type == "AND" || type == "OR" || type == "NOT" ||
        type == "XOR" || type == "NAND" || type == "NOR" || type == "XNOR") {
        return true;
    }
    else {
        return false;
    }
}

bool exists(int id) {
    if (id >= 0 && id < components.size()) {
        return true;
    }
    else {
        return false;
    }
}

int input_count(string type) {
    if (type == "SWITCH") {
        return 0;
    }
    else if (type == "NOT" || type == "LAMP") {
        return 1;
    }
    else {
        return 2;
    }
}

bool evaluate(string type, bool a, bool b) {
    if (type == "AND") {
        return AND(a, b);
    }
    else if (type == "OR") {
        return OR(a, b);
    }
    else if (type == "NOT") {
        return NOT(a);
    }
    else if (type == "XOR") {
        return XOR(a, b);
    }
    else if (type == "NAND") {
        return NAND(a, b);
    }
    else if (type == "NOR") {
        return NOR(a, b);
    }
    else if (type == "XNOR") {
        return XNOR(a, b);
    }
    else if (type == "LAMP") {
        return a;
    }
    else {
        return false;
    }
}

bool source_value(int id) {
    if (id == -1) {
        return false;
    }
    else {
        return components[id].output;
    }
}

void simulate() {
    for (int pass = 0; pass < components.size(); pass++) {
        for (int i = 0; i < components.size(); i++) {
            if (components[i].type != "SWITCH") {
                bool a = source_value(components[i].source_a);
                bool b = source_value(components[i].source_b);
                components[i].output = evaluate(components[i].type, a, b);
            }
        }
    }
}

bool create_component(string type) {
    type = to_upper(type);

    if (is_valid_type(type) == false) {
        cout << "Unknown type: " << type << "\n";
        return false;
    }

    Component component;
    component.id = components.size();
    component.type = type;
    component.source_a = -1;
    component.source_b = -1;
    component.output = false;
    component.x = 0;
    component.y = 0;

    components.push_back(component);
    simulate();
    return true;
}

bool connect(int from, int to, char pin) {
    if (exists(from) == false || exists(to) == false) {
        cout << "There is no component with that id!\n";
        return false;
    }
    if (from == to) {
        cout << "A component can't be connected to itself!\n";
        return false;
    }
    if (components[from].type == "LAMP") {
        cout << "A LAMP has no output!\n";
        return false;
    }
    if (components[to].type == "SWITCH") {
        cout << "A SWITCH has no inputs!\n";
        return false;
    }

    if (pin == 'a' || pin == 'A') {
        components[to].source_a = from;
    }
    else if (pin == 'b' || pin == 'B') {
        if (input_count(components[to].type) == 1) {
            cout << "A " << components[to].type << " only has input a!\n";
            return false;
        }
        components[to].source_b = from;
    }
    else {
        cout << "The pin has to be a or b!\n";
        return false;
    }

    simulate();
    return true;
}

bool disconnect(int id, char pin) {
    if (exists(id) == false) {
        cout << "There is no component with that id!\n";
        return false;
    }

    if (pin == 'a' || pin == 'A') {
        components[id].source_a = -1;
    }
    else if (pin == 'b' || pin == 'B') {
        components[id].source_b = -1;
    }
    else {
        cout << "The pin has to be a or b!\n";
        return false;
    }

    simulate();
    return true;
}

bool set_switch(int id, bool value) {
    if (exists(id) == false) {
        cout << "There is no component with that id!\n";
        return false;
    }
    if (components[id].type != "SWITCH") {
        cout << "Only a SWITCH can be turned on or off!\n";
        return false;
    }

    components[id].output = value;
    simulate();
    return true;
}

int pin_a_y(int id) {
    if (input_count(components[id].type) == 1) {
        return components[id].y + 25;
    }
    else {
        return components[id].y + 15;
    }
}

int pin_b_y(int id) {
    return components[id].y + 35;
}

int output_x(int id) {
    return components[id].x + 80;
}

int output_y(int id) {
    return components[id].y + 25;
}

bool mouse_near(int mouse_x, int mouse_y, int point_x, int point_y) {
    double distance = sqrt(pow(mouse_x - point_x, 2) + pow(mouse_y - point_y, 2));
    if (distance < 10) {
        return true;
    }
    else {
        return false;
    }
}

int box_at(int mouse_x, int mouse_y) {
    int found = -1;
    for (int i = 0; i < components.size(); i++) {
        int x = components[i].x;
        int y = components[i].y;
        if (mouse_x >= x && mouse_x <= x + 80 && mouse_y >= y && mouse_y <= y + 50) {
            found = i;
        }
    }
    return found;
}

int output_pin_at(int mouse_x, int mouse_y) {
    int found = -1;
    for (int i = 0; i < components.size(); i++) {
        if (components[i].type != "LAMP") {
            if (mouse_near(mouse_x, mouse_y, output_x(i), output_y(i)) == true) {
                found = i;
            }
        }
    }
    return found;
}

int input_a_at(int mouse_x, int mouse_y) {
    int found = -1;
    for (int i = 0; i < components.size(); i++) {
        if (input_count(components[i].type) >= 1) {
            if (mouse_near(mouse_x, mouse_y, components[i].x, pin_a_y(i)) == true) {
                found = i;
            }
        }
    }
    return found;
}

int input_b_at(int mouse_x, int mouse_y) {
    int found = -1;
    for (int i = 0; i < components.size(); i++) {
        if (input_count(components[i].type) == 2) {
            if (mouse_near(mouse_x, mouse_y, components[i].x, pin_b_y(i)) == true) {
                found = i;
            }
        }
    }
    return found;
}

void draw_wires() {
    for (int i = 0; i < components.size(); i++) {
        int a = components[i].source_a;
        int b = components[i].source_b;

        if (a != -1) {
            Color color = DARKGRAY;
            if (components[a].output == true) {
                color = LIME;
            }
            DrawLine(output_x(a), output_y(a), components[i].x, pin_a_y(i), color);
        }

        if (b != -1) {
            Color color = DARKGRAY;
            if (components[b].output == true) {
                color = LIME;
            }
            DrawLine(output_x(b), output_y(b), components[i].x, pin_b_y(i), color);
        }
    }
}

void draw_component(int id) {
    int x = components[id].x;
    int y = components[id].y;
    string type = components[id].type;

    Color fill = LIGHTGRAY;
    if (type == "SWITCH" && components[id].output == true) {
        fill = LIME;
    }
    if (type == "LAMP" && components[id].output == true) {
        fill = YELLOW;
    }

    DrawRectangle(x, y, 80, 50, fill);
    DrawRectangleLines(x, y, 80, 50, BLACK);

    DrawText(type.c_str(), x + 10, y + 17, 16, BLACK);
    DrawText(to_string(id).c_str(), x + 3, y + 3, 10, BLACK);

    if (input_count(type) >= 1) {
        DrawCircle(x, pin_a_y(id), 6, DARKBLUE);
    }
    if (input_count(type) == 2) {
        DrawCircle(x, pin_b_y(id), 6, DARKBLUE);
    }

    if (type != "LAMP") {
        Color pin_color = MAROON;
        if (components[id].output == true) {
            pin_color = LIME;
        }
        DrawCircle(output_x(id), output_y(id), 6, pin_color);
    }
}

void add_at_mouse(string type, int mouse_x, int mouse_y) {
    if (create_component(type) == true) {
        int last = components.size() - 1;
        components[last].x = mouse_x - 40;
        components[last].y = mouse_y - 25;
    }
}

int main()
{
    InitWindow(1100, 700, "Logic Gate Simulator");
    SetTargetFPS(60);

    int dragging = -1;
    int wire_from = -1;

    while (!WindowShouldClose())
    {
        int mouse_x = GetMouseX();
        int mouse_y = GetMouseY();

        if (IsKeyPressed(KEY_ONE)) {
            add_at_mouse("SWITCH", mouse_x, mouse_y);
        }
        if (IsKeyPressed(KEY_TWO)) {
            add_at_mouse("LAMP", mouse_x, mouse_y);
        }
        if (IsKeyPressed(KEY_THREE)) {
            add_at_mouse("AND", mouse_x, mouse_y);
        }
        if (IsKeyPressed(KEY_FOUR)) {
            add_at_mouse("OR", mouse_x, mouse_y);
        }
        if (IsKeyPressed(KEY_FIVE)) {
            add_at_mouse("NOT", mouse_x, mouse_y);
        }
        if (IsKeyPressed(KEY_SIX)) {
            add_at_mouse("XOR", mouse_x, mouse_y);
        }
        if (IsKeyPressed(KEY_SEVEN)) {
            add_at_mouse("NAND", mouse_x, mouse_y);
        }
        if (IsKeyPressed(KEY_EIGHT)) {
            add_at_mouse("NOR", mouse_x, mouse_y);
        }
        if (IsKeyPressed(KEY_NINE)) {
            add_at_mouse("XNOR", mouse_x, mouse_y);
        }
        if (IsKeyPressed(KEY_C)) {
            components.clear();
        }

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            int out_pin = output_pin_at(mouse_x, mouse_y);
            int in_a = input_a_at(mouse_x, mouse_y);
            int in_b = input_b_at(mouse_x, mouse_y);
            int box = box_at(mouse_x, mouse_y);

            if (out_pin != -1) {
                wire_from = out_pin;
            }
            else if (in_a != -1) {
                disconnect(in_a, 'a');
            }
            else if (in_b != -1) {
                disconnect(in_b, 'b');
            }
            else if (box != -1) {
                dragging = box;
            }
        }

        if (dragging != -1) {
            components[dragging].x = mouse_x - 40;
            components[dragging].y = mouse_y - 25;
        }

        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            if (wire_from != -1) {
                int in_a = input_a_at(mouse_x, mouse_y);
                int in_b = input_b_at(mouse_x, mouse_y);
                if (in_a != -1) {
                    connect(wire_from, in_a, 'a');
                }
                else if (in_b != -1) {
                    connect(wire_from, in_b, 'b');
                }
            }
            wire_from = -1;
            dragging = -1;
        }

        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
            int box = box_at(mouse_x, mouse_y);
            if (box != -1 && components[box].type == "SWITCH") {
                if (components[box].output == true) {
                    set_switch(box, false);
                }
                else {
                    set_switch(box, true);
                }
            }
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        draw_wires();

        if (wire_from != -1) {
            DrawLine(output_x(wire_from), output_y(wire_from), mouse_x, mouse_y, ORANGE);
        }

        for (int i = 0; i < components.size(); i++) {
            draw_component(i);
        }

        DrawText("Keys: 1 SWITCH  2 LAMP  3 AND  4 OR  5 NOT  6 XOR  7 NAND  8 NOR  9 XNOR  C clear all",
            10, 10, 18, DARKGRAY);
        DrawText("Drag box = move   Right click switch = on/off   Drag from right pin to left pin = wire   Click left pin = remove wire",
            10, 670, 16, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
}
