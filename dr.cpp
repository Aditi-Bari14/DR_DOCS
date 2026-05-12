// // //!nvidia-smi

// // %%writefile cuda_program.cu

// // #include <iostream>
// // #include <cuda.h>
// // #include <chrono>

// // using namespace std;
// // using namespace std::chrono;

// // // ---------------- VECTOR ADDITION ----------------

// // // CUDA Kernel for Vector Addition
// // __global__ void vectorAdd(int *A, int *B, int *C, int n)
// // {
// //     int i = blockIdx.x * blockDim.x + threadIdx.x;

// //     if (i < n)
// //     {
// //         C[i] = A[i] + B[i];
// //     }
// // }

// // // Sequential Vector Addition
// // void sequentialVectorAdd(int *A, int *B, int *C, int n)
// // {
// //     for (int i = 0; i < n; i++)
// //     {
// //         C[i] = A[i] + B[i];
// //     }
// // }

// // // ---------------- MATRIX MULTIPLICATION ----------------

// // // CUDA Kernel for Matrix Multiplication
// // __global__ void matrixMul(int *A, int *B, int *C, int N)
// // {
// //     int row = blockIdx.y * blockDim.y + threadIdx.y;
// //     int col = blockIdx.x * blockDim.x + threadIdx.x;

// //     if (row < N && col < N)
// //     {
// //         int sum = 0;

// //         for (int k = 0; k < N; k++)
// //         {
// //             sum += A[row * N + k] * B[k * N + col];
// //         }

// //         C[row * N + col] = sum;
// //     }
// // }

// // // Sequential Matrix Multiplication
// // void sequentialMatrixMul(int *A, int *B, int *C, int N)
// // {
// //     for (int i = 0; i < N; i++)
// //     {
// //         for (int j = 0; j < N; j++)
// //         {
// //             int sum = 0;

// //             for (int k = 0; k < N; k++)
// //             {
// //                 sum += A[i * N + k] * B[k * N + j];
// //             }

// //             C[i * N + j] = sum;
// //         }
// //     }
// // }

// // // ---------------- MAIN FUNCTION ----------------

// // int main()
// // {
// //     // =========================================================
// //     // VECTOR ADDITION
// //     // =========================================================

// //     int n = 100000;

// //     int size = n * sizeof(int);

// //     int *A = new int[n];
// //     int *B = new int[n];
// //     int *C_seq = new int[n];
// //     int *C_par = new int[n];

// //     for (int i = 0; i < n; i++)
// //     {
// //         A[i] = i;
// //         B[i] = i;
// //     }

// //     // Sequential Timing
// //     auto start = high_resolution_clock::now();

// //     sequentialVectorAdd(A, B, C_seq, n);

// //     auto end = high_resolution_clock::now();

// //     auto duration = duration_cast<microseconds>(end - start);

// //     cout << "\n===== VECTOR ADDITION =====\n";
// //     cout << "Sequential Time: "
// //          << duration.count() << " microseconds\n";

// //     // CUDA Memory
// //     int *d_A, *d_B, *d_C;

// //     cudaMalloc((void**)&d_A, size);
// //     cudaMalloc((void**)&d_B, size);
// //     cudaMalloc((void**)&d_C, size);

// //     cudaMemcpy(d_A, A, size, cudaMemcpyHostToDevice);
// //     cudaMemcpy(d_B, B, size, cudaMemcpyHostToDevice);

// //     // Parallel Timing
// //     start = high_resolution_clock::now();

// //     vectorAdd<<<(n + 255)/256, 256>>>(d_A, d_B, d_C, n);

// //     cudaDeviceSynchronize();

// //     end = high_resolution_clock::now();

// //     duration = duration_cast<microseconds>(end - start);

// //     cudaMemcpy(C_par, d_C, size, cudaMemcpyDeviceToHost);

// //     cout << "Parallel CUDA Time: "
// //          << duration.count() << " microseconds\n";

// //     // =========================================================
// //     // MATRIX MULTIPLICATION
// //     // =========================================================

// //     int N = 200;

// //     int matrixSize = N * N * sizeof(int);

// //     int *M1 = new int[N * N];
// //     int *M2 = new int[N * N];
// //     int *M_seq = new int[N * N];
// //     int *M_par = new int[N * N];

// //     for (int i = 0; i < N * N; i++)
// //     {
// //         M1[i] = 1;
// //         M2[i] = 1;
// //     }

// //     // Sequential Matrix Timing
// //     start = high_resolution_clock::now();

// //     sequentialMatrixMul(M1, M2, M_seq, N);

// //     end = high_resolution_clock::now();

// //     duration = duration_cast<microseconds>(end - start);

// //     cout << "\n===== MATRIX MULTIPLICATION =====\n";
// //     cout << "Sequential Time: "
// //          << duration.count() << " microseconds\n";

// //     int *d_M1, *d_M2, *d_M3;

// //     cudaMalloc((void**)&d_M1, matrixSize);
// //     cudaMalloc((void**)&d_M2, matrixSize);
// //     cudaMalloc((void**)&d_M3, matrixSize);

// //     cudaMemcpy(d_M1, M1, matrixSize, cudaMemcpyHostToDevice);
// //     cudaMemcpy(d_M2, M2, matrixSize, cudaMemcpyHostToDevice);

// //     dim3 threads(16, 16);

// //     dim3 blocks((N + 15)/16, (N + 15)/16);

// //     // Parallel Matrix Timing
// //     start = high_resolution_clock::now();

// //     matrixMul<<<blocks, threads>>>(d_M1, d_M2, d_M3, N);

// //     cudaDeviceSynchronize();

// //     end = high_resolution_clock::now();

// //     duration = duration_cast<microseconds>(end - start);

// //     cudaMemcpy(M_par, d_M3, matrixSize, cudaMemcpyDeviceToHost);

// //     cout << "Parallel CUDA Time: "
// //          << duration.count() << " microseconds\n";

// //     // Free CUDA Memory
// //     cudaFree(d_A);
// //     cudaFree(d_B);
// //     cudaFree(d_C);

// //     cudaFree(d_M1);
// //     cudaFree(d_M2);
// //     cudaFree(d_M3);

// //     return 0;
// // }


// //!nvcc cuda_program.cu -o cuda_program


// // !./cuda_program


// DL1: # Step 1: Import libraries
// import pandas as pd
// import numpy as np
// from sklearn.preprocessing import StandardScaler
// from tensorflow.keras.models import Sequential
// from tensorflow.keras.layers import Dense
// # Step 2: Load Dataset
// from tensorflow.keras.datasets import boston_housing
// (X_train, y_train), (X_test, y_test) = boston_housing.load_data()
// print("Boston Housing dataset loaded using TensorFlow")
// # data = pd.read_csv("boston-housing-dataset.csv")
// # X = data.iloc[:, :-1].values
// # y = data.iloc[:, -1].values
// # from sklearn.model_selection import train_test_split
// # X_train, X_test, y_train, y_test = train_test_split(X, y, test_size=0.2)
// #print("Dataset loaded using CSV file")
// # Step 3: Feature Scaling
// scaler = StandardScaler()
// X_train = scaler.fit_transform(X_train)
// X_test = scaler.transform(X_test)
// # Step 4: Build ANN/DNN Model
// model = Sequential()
// model.add(Dense(64, activation='relu', input_dim=X_train.shape[1]))
// model.add(Dense(32, activation='relu'))
// model.add(Dense(1))   # Output layer
// # Step 5: Compile Model
// model.compile(optimizer='adam', loss='mse')
// # Step 6: Train Model
// history = model.fit(X_train, y_train, epochs=50, batch_size=8)
// # Step 7: Evaluate Model
// loss = model.evaluate(X_test, y_test)
// print("Test Loss:", loss)
// # Step 8: Predict Output
// y_pred = model.predict(X_test)
// print("Predicted House Prices:")
// print(y_pred[:5])
// # Step 9: Loss Graph 
// import matplotlib.pyplot as plt
// history = model.fit(X_train, y_train, epochs=50, batch_size=8)
// plt.plot(history.history['loss'])
// plt.title('Model Loss')
// plt.xlabel('Epochs')
// plt.ylabel('Loss') 
// plt.show()



// DL2: # Step 1: Import libraries
// import pandas as pd
// import tensorflow as tf
// from sklearn.model_selection import train_test_split
// from tensorflow.keras.preprocessing.text import Tokenizer
// from tensorflow.keras.preprocessing.sequence import pad_sequences
// from tensorflow.keras import layers
// from tensorflow.keras.layers import Dense
// from tensorflow.keras.models import Sequential
// import matplotlib.pyplot as plt
// # if:
// (x_train, y_train), (x_test, y_test) = tf.keras.datasets.imdb.load_data(num_words=10000)
// x_train = pad_sequences(x_train, maxlen=200)
// x_test = pad_sequences(x_test, maxlen=200)
// print("IMDB dataset loaded using TensorFlow")
// #else:
// # data = pd.read_csv("IMDB Dataset.csv")
// # reviews = data['review']
// # sentiments = data['sentiment']
// # sentiments = sentiments.map({'positive':1, 'negative':0})
// # x_train, x_test, y_train, y_test = train_test_split(
// # reviews,
// # sentiments,
// # test_size=0.2)
// # tokenizer = Tokenizer(num_words=10000)
// # tokenizer.fit_on_texts(x_train)
// # x_train = tokenizer.texts_to_sequences(x_train)
// # x_test = tokenizer.texts_to_sequences(x_test)
// # x_train = pad_sequences(x_train, maxlen=200)
// # x_test = pad_sequences(x_test, maxlen=200)
// # print("IMDB dataset loaded using CSV file")
// # Step 3: Build ANN/DNN Model
// model = Sequential([
// layers.Embedding(10000,16),
// layers.GlobalAveragePooling1D(),
// layers.Dense(16, activation='relu'),
// layers.Dense(1, activation='sigmoid')])
// # Step 4: Compile Model
// model.compile(
// loss='binary_crossentropy',
// optimizer='adam',
// metrics=['accuracy'])
// # Step 5: Train Model
// history = model.fit(x_train,y_train,epochs=10,
// batch_size=512,
// validation_split=0.2)
// # Step 6: Evaluate Model
// acc = model.evaluate(x_test, y_test)
// print("Test Accuracy:", acc)
// # Step 7: Accuracy Graph
// history = history.history
// plt.plot(history['accuracy'], label='Train Accuracy')
// plt.plot(history['val_accuracy'], label='Validation Accuracy')
// plt.title('Model Accuracy')
// plt.xlabel('Epochs')
// plt.ylabel('Accuracy') 
// plt.legend() plt.show()



// DL3: import tensorflow as tf
// from tensorflow.keras import layers, models
// (x_train, y_train), (x_test, y_test) = tf.keras.datasets.fashion_mnist.load_data()
// print("Dataset loaded successfully from TensorFlow.")
// # Use SMALL subset
// x_train = x_train[:5000]
// y_train = y_train[:5000]
// x_test = x_test[:1000]
// y_test = y_test[:1000]
// # Normalize (0–255 → 0–1)
// x_train = x_train / 255.0
// x_test = x_test / 255.0
// # Reshape for CNN
// x_train = x_train.reshape(-1, 28, 28, 1)
// x_test = x_test.reshape(-1, 28, 28, 1)
// # CNN model
// model = models.Sequential([
// layers.Conv2D(32, (3,3), activation='relu', input_shape=(28,28,1)),
// layers.MaxPooling2D((2,2)),
// layers.Conv2D(64, (3,3), activation='relu'),
// layers.MaxPooling2D((2,2)),
// layers.Flatten(),
// layers.Dense(64, activation='relu'),
// layers.Dense(10, activation='softmax')]) # 10 classes
// # Compile model
// model.compile(optimizer='adam', loss='sparse_categorical_crossentropy',
// metrics=['accuracy'])
// # Train model
// history = model.fit(x_train, y_train, epochs=5,validation_data=(x_test, y_test))
// # Evaluate
// loss, acc = model.evaluate(x_test, y_test)
// print("Test Accuracy:", acc)
// import matplotlib.pyplot as plt
// # Accuracy plot &Loss plot
// plt.plot(history.history['accuracy'], label='Training Accuracy')
// plt.plot(history.history['val_accuracy'], label='Validation Accuracy')
// plt.title('Model Accuracy')
// plt.xlabel('Epochs')
// plt.ylabel('Accuracy')
// plt.legend()
// plt.show()
// plt.plot(history.history['loss'], label='Training Loss')
// plt.plot(history.history['val_loss'], label='Validation Loss')
// plt.title('Model Loss')
// plt.xlabel('Epochs')
// plt.ylabel('Loss')
// plt.legend()
// plt.show()

// DL4: import numpy as np
// import pandas as pd
// import matplotlib.pyplot as plt
// from sklearn.preprocessing import MinMaxScaler
// from tensorflow.keras.models import Sequential
// from tensorflow.keras.layers import LSTM, Dense
// data = pd.read_csv('goog.csv')
// data = data[['Close']].values
// # 2. Feature Scaling
// scaler = MinMaxScaler(feature_range=(0, 1))
// data_scaled = scaler.fit_transform(data)
// # 3. Create training data
// X_train = []
// y_train = []
// # Changed window size from 60 to 10
// for i in range(10, len(data_scaled)):
//     X_train.append(data_scaled[i-10:i, 0])
//     y_train.append(data_scaled[i, 0])
// X_train = np.array(X_train)
// y_train = np.array(y_train)
// # Reshape for RNN input
// X_train = np.reshape(X_train, (X_train.shape[0], X_train.shape[1], 1))
// # 4. Build RNN model (LSTM)
// model = Sequential()
// model.add(LSTM(units=50, return_sequences=True,
//                input_shape=(X_train.shape[1], 1)))
// model.add(LSTM(units=50))
// model.add(Dense(1))
// # 5. compile, Train
// model.compile(optimizer='adam',loss='mean_squared_error')
// model.fit(X_train, y_train,
//           epochs=5,
//           batch_size=32)
// # 6. Prepare test data
// test_data = data_scaled
// X_test = []
// y_test = data[10:]
// for i in range(10, len(test_data)):
//     X_test.append(test_data[i-10:i, 0])
// X_test = np.array(X_test)
// X_test = np.reshape(X_test,(X_test.shape[0],X_test.shape[1],1))
// # 7. Prediction
// predicted = model.predict(X_test)
// predicted = scaler.inverse_transform(predicted)
// # 8. Visualization
// plt.figure(figsize=(10,5))
// # Actual stock prices
// plt.plot(y_test,color='blue',marker='o',label='Actual Google Stock Price')
// # Predicted stock prices
// plt.plot(predicted,color='red',marker='o',label='Predicted Stock Price')
// plt.title('Google Stock Price Prediction using RNN (LSTM)')
// plt.xlabel('Time')
// plt.ylabel('Stock Price')
// plt.legend()
// plt.grid(True)
// plt.show()

