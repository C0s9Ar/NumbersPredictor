# NumbersPredictor (1️⃣ -> 1)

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

Requirements: C++20 compiler (GCC, Clang or MSVC), CMake 3.20+, Conan 2.

```bash
git clone https://github.com/C0s9Ar/NumbersPredictor.git
cd NumbersPredictor
conan install . --output-folder=build --build=missing
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

The `res` folder (models, dataset, fonts, images) is copied next to the executable after the build. Run it from that folder:

```bash
cd build && ./NumbersPredictor
```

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
