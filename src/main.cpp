#include <iostream>
#include <map>
#include <fstream>
#include <string>

#include "SFML/Graphics.hpp"
#include "imgui.h"
#include "imgui_stdlib.h"
#include "imgui-SFML.h"
#include "ImGuiColorTextEdit/TextEditor.h"
#include "wfile_dialog.h"

TextEditor text_editor;
enum EditorStatus { NONE, SAVED };
std::map<EditorStatus, std::string> status_to_string = {
    { EditorStatus::NONE, "None" }, { EditorStatus::SAVED, "Saved" }
};
std::string status = status_to_string[EditorStatus::NONE];
std::string file = "untiled.txt";

std::string readFromFile(const std::string& file_path) {
    std::string buffer;
    std::string line;
    std::ifstream file(file_path);
    if (file.is_open())
        while (std::getline(file, line))
            buffer += line + "\n";
    file.close();
    return buffer;
}

void writeToFile(const std::string& file_path, const std::string& text) {
    std::ofstream file(file_path);
    if (file.is_open()) file << text;
    file.close();
}

void saveAs() {
    if (WFileDialog::getInstance()->openSaveFileDialog()) {
        writeToFile(WFileDialog::getInstance()->getFile().string(), text_editor.GetText());
        status = status_to_string[EditorStatus::SAVED];
    }
}

void save(const std::string& buffer) {
    if (file != "untiled.txt") {
        writeToFile(file, buffer);
        status = status_to_string[EditorStatus::SAVED];
    } else saveAs();
}

void open() {
    if (WFileDialog::getInstance()->openFileDialog()) {
        file = WFileDialog::getInstance()->getFile().string();
        text_editor.SetText(readFromFile(file));
        status = status_to_string[EditorStatus::NONE];
    }
}

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd) {
    sf::RenderWindow* window = new sf::RenderWindow(sf::VideoMode({ 1000, 500 }), "Simple Text Editor", sf::Style::Close | sf::Style::Resize);
    ImGui::CreateContext();
    ImGuiIO* io;
    io = &ImGui::GetIO();
    io->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io->Fonts->AddFontDefault();

    ImGui::SFML::Init(*window);
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_MenuBar;
    WFileDialog::getInstance()->setInitialDir("C:\\");
    text_editor.SetColorizerEnable(false);

    sf::Clock delta_clock;
    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    while (window->isOpen()) {
        while (const auto event = window->pollEvent()) {
            ImGui::SFML::ProcessEvent(*window, *event);
            if(event->is<sf::Event::Closed>()) window->close();
            if (auto resized = event->getIf<sf::Event::Resized>()) {
                window->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, sf::Vector2f(resized->size))));
            }
            if (const auto* btn = event->getIf<sf::Event::KeyPressed>()) {
                if (btn->scancode == sf::Keyboard::Scancode::Escape) window->close();
                if (btn->scancode == sf::Keyboard::Scancode::LControl || btn->scancode == sf::Keyboard::Scancode::RControl) {
                    if (btn->scancode == sf::Keyboard::Scancode::A) text_editor.SelectAll();
                    if (btn->scancode == sf::Keyboard::Scancode::Z) text_editor.Undo();
                    if (btn->scancode == sf::Keyboard::Scancode::Y) text_editor.Redo();
                    if (btn->scancode == sf::Keyboard::Scancode::C) text_editor.Copy();
                    if (btn->scancode == sf::Keyboard::Scancode::V) text_editor.Paste();
                    if (btn->scancode == sf::Keyboard::Scancode::X) text_editor.Cut();
                }
            }
        }
        ImGui::SFML::Update(*window, delta_clock.restart());
        viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);
        ImGui::Begin("##Window", nullptr, flags | ImGuiWindowFlags_NoBringToFrontOnFocus);
        if (ImGui::BeginMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                if (ImGui::MenuItem("Open", "Ctrl+O")) open();
                if (ImGui::MenuItem("Save", "Ctrl+S")) save(text_editor.GetText());
                if (ImGui::MenuItem("Save as", "Ctrl+Shift+S")) saveAs();
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("View")) {
                if (ImGui::MenuItem("Undo", "Ctrl+Z")) text_editor.Undo();
                if (ImGui::MenuItem("Redo", "Ctrl+Y")) text_editor.Redo();
                if (ImGui::MenuItem("Copy", "Ctrl+C")) text_editor.Copy();
                if (ImGui::MenuItem("Paste", "Ctrl+V")) text_editor.Paste();
                if (ImGui::MenuItem("Cut", "Ctrl+X")) text_editor.Cut();
                if (ImGui::MenuItem("Select all", "Ctrl+A")) text_editor.SelectAll();
                ImGui::EndMenu();
            }
            ImGui::EndMenuBar();
        }
        text_editor.Render("Content");
        if (ImGui::Shortcut(ImGuiKey_ModCtrl | ImGuiKey_O, ImGuiInputFlags_RouteGlobal)) open();
        if (ImGui::Shortcut(ImGuiKey_ModCtrl | ImGuiKey_S, ImGuiInputFlags_RouteGlobal)) save(text_editor.GetText());
        if (ImGui::Shortcut(ImGuiKey_ModCtrl | ImGuiKey_ModShift | ImGuiKey_S, ImGuiInputFlags_RouteGlobal))  saveAs();
        ImGui::End();
        ImGui::SetNextWindowSize(viewport->WorkSize);
        ImGui::SetNextWindowPos(ImVec2(viewport->WorkPos.x, viewport->WorkSize.y - 20));
        ImGui::Begin("##StatusBar", nullptr, flags);
        if (ImGui::BeginMenuBar()) {
            if (text_editor.IsTextChanged()) status = status_to_string[EditorStatus::NONE];
            ImGui::Text("Col: %i | Status: %s | Current File: %s", text_editor.GetCursorPosition().mColumn, status.c_str(), file.c_str());
            ImGui::EndMenuBar();
        }
        ImGui::End();
        window->clear();
        ImGui::SFML::Render(*window);
        window->display();
    }
    ImGui::SFML::Shutdown();
    return EXIT_SUCCESS;
}