#include <iostream>
#include <memory>

class Button {
public:
    virtual void render() = 0;
    virtual ~Button() = default;
};

class Checkbox {
public:
    virtual void render() = 0;
    virtual ~Checkbox() = default;
};

class WindowsButton : public Button {
public:
    void render() override {
        std::cout << "Windows Button\n";
    }
};

class WindowsCheckbox : public Checkbox {
public:
    void render() override {
        std::cout << "Windows Checkbox\n";
    }
};

class LinuxButton : public Button {
public:
    void render() override {
        std::cout << "Linux Button\n";
    }
};

class LinuxCheckbox : public Checkbox {
public:
    void render() override {
        std::cout << "Linux Checkbox\n";
    }
};

class GUIFactory {
public:
    virtual std::unique_ptr<Button> createButton() = 0;

    virtual std::unique_ptr<Checkbox> createCheckbox() = 0;

    virtual ~GUIFactory() = default;
};

class WindowsFactory : public GUIFactory {
public:
    std::unique_ptr<Button> createButton() override {
        return std::make_unique<WindowsButton>();
    }

    std::unique_ptr<Checkbox> createCheckbox() override {
        return std::make_unique<WindowsCheckbox>();
    }
};

class LinuxFactory : public GUIFactory {
public:
    std::unique_ptr<Button> createButton() override {
        return std::make_unique<LinuxButton>();
    }

    std::unique_ptr<Checkbox> createCheckbox() override {
        return std::make_unique<LinuxCheckbox>();
    }
};

class Application {
private:
    std::unique_ptr<Button> button;
    std::unique_ptr<Checkbox> checkbox;

public:
    Application(GUIFactory& factory) {
        button = factory.createButton();
        checkbox = factory.createCheckbox();
    }

    void render() {
        button->render();
        checkbox->render();
    }
};

int main() {
    WindowsFactory windowsFactory;
    Application windowsApp(windowsFactory);
    windowsApp.render();

    LinuxFactory linuxFactory;
    Application linuxApp(linuxFactory);
    linuxApp.render();

    return 0;
}