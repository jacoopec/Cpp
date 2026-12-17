#include <iostream>

class Camera {
public:
    virtual void connect() = 0;
    virtual void capture() = 0;

    virtual ~Camera() = default;
};

class CameraSDK_A {
public:
    void openDevice() {
        std::cout << "Camera A connected\n";
    }

    void grabFrame() {
        std::cout << "Camera A image acquired\n";
    }
};

class CameraSDK_B {
public:
    void initialize() {
        std::cout << "Camera B connected\n";
    }

    void takeSnapshot() {
        std::cout << "Camera B image acquired\n";
    }
};

class CameraAdapterA : public Camera {
private:
    CameraSDK_A sdk;

public:
    void connect() override {
        sdk.openDevice();
    }

    void capture() override {
        sdk.grabFrame();
    }
};

class CameraAdapterB : public Camera {
private:
    CameraSDK_B sdk;

public:
    void connect() override {
        sdk.initialize();
    }

    void capture() override {
        sdk.takeSnapshot();
    }
};