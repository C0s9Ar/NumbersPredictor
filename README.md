# NumbersPredictor (1️⃣ -> 1)

[![build](https://github.com/C0s9Ar/NumbersPredictor/actions/workflows/build.yml/badge.svg)](https://github.com/C0s9Ar/NumbersPredictor/actions/workflows/build.yml)

![изображение](https://github.com/user-attachments/assets/6cf39218-8ce1-4ed3-813c-4ea4eb1c32e1)

Handwritten digit recognition in C++ with a neural network written from scratch: no ML libraries, own matrix math, backpropagation and training loop. Draw a digit with the mouse and the app recognizes it.

## Results

Accuracy on the 10,000 test images of MNIST (binarized, preprocessed the same way as in the app):

| Model | Architecture | Accuracy |
| --- | --- | --- |
| model1 | 784-256-10 | 97.5% |
| model2 | 784-256-10 | 97.5% |
| model3 | 784-256-128-10 | 96.7% |
| model4 | 784-256-10 | 94.7% |
| model5 | 784-256-128-10 | 93.5% |
| model6 | 784-256-10 | 92.9% |

The app runs all six models and takes a majority vote.

## How it works

- Fully connected network on an own `Matrix` class: forward pass, backpropagation, SGD with exponentially decaying learning rate
- Activation functions: sigmoid, leaky ReLU (clipped above 1), leaky tanh
- Xavier weight initialization, OpenMP for matrix operations
- Preprocessing: the drawn digit is cropped to its bounding box, scaled and centered in 28x28, like the training data
- Models are saved in a simple text format (`.nnm`) and loaded at startup
- GUI on SFML with own widgets: drawing canvas, buttons, slider, menu

## Build

Needs a C++20 compiler, CMake 3.20+ and Git. The app uses SFML 2 (SFML 3 changed its API): if SFML 2.5+ is installed in the system, CMake takes it from there, otherwise it downloads SFML 2.6.2 from GitHub and builds it together with the app.

```bash
git clone https://github.com/C0s9Ar/NumbersPredictor.git
cd NumbersPredictor
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

The `res` folder (models, dataset, font, images) is copied next to the executable, so run the app from there:

- Linux: `cd build && ./NumbersPredictor`
- Windows (Visual Studio): `cd build\Release` and run `NumbersPredictor.exe`

### Linux

The quickest way is SFML from the package manager:

```bash
sudo dnf install gcc-c++ cmake git SFML-devel libX11-devel   # Fedora
sudo apt install g++ cmake git libsfml-dev libx11-dev        # Ubuntu / Debian
```

Without it, CMake builds SFML from source, which needs SFML's own dependencies (X11, Xrandr, Xcursor, OpenGL, udev and FreeType dev packages). To always build SFML from GitHub, add `-DUSE_SYSTEM_SFML=OFF`.

## Project structure

```
src/NumbersClassifier/NeuralNetwork/   network, matrix math, activation functions
src/NumbersClassifier/DataLoader/      dataset reader
src/NumbersClassifier/                 preprocessing and ensemble voting
src/Widget/, src/Window/, src/Application/   GUI on SFML
res/                                   trained models, dataset, assets
```

## License

MIT
