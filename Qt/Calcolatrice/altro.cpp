    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            pixels[y * width + x] = 100;
                // static_cast<uint8_t>(x);
        }
    }

    // Costruisce QImage copiando i pixel
    QImage image(
        pixels.data(),
        width,
        height,
        width,
        QImage::Format_Grayscale8
    );
    labeli->setPixmap(QPixmap::fromImage(image.copy()));