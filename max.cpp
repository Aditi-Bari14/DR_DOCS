// #include <iostream>
// #include <vector>
// #include <omp.h>

// using namespace std;

// int main()
// {
//     int n;

//     cout << "Enter number of elements: ";
//     cin >> n;

//     vector<int> arr(n);

//     cout << "Enter elements:\n";

//     for (int i = 0; i < n; i++)
//     {
//         cin >> arr[i];
//     }

//     // ---------------- Sequential ----------------

//     int seq_min = arr[0];
//     int seq_max = arr[0];
//     int seq_sum = 0;
//     double seq_avg;

//     double start = omp_get_wtime();

//     for (int i = 0; i < n; i++)
//     {
//         if (arr[i] < seq_min)
//             seq_min = arr[i];

//         if (arr[i] > seq_max)
//             seq_max = arr[i];

//         seq_sum += arr[i];
//     }

//     seq_avg = (double)seq_sum / n;

//     double end = omp_get_wtime();

//     cout << "\nSequential Results:\n";
//     cout << "Minimum = " << seq_min << endl;
//     cout << "Maximum = " << seq_max << endl;
//     cout << "Sum = " << seq_sum << endl;
//     cout << "Average = " << seq_avg << endl;

//     cout << "Execution Time: "
//          << end - start << " seconds\n";

//     // ---------------- Parallel ----------------

//     int par_min = arr[0];
//     int par_max = arr[0];
//     int par_sum = 0;
//     double par_avg;

//     start = omp_get_wtime();

//     #pragma omp parallel for reduction(min:par_min)
//     for (int i = 0; i < n; i++)
//     {
//         if (arr[i] < par_min)
//             par_min = arr[i];
//     }

//     #pragma omp parallel for reduction(max:par_max)
//     for (int i = 0; i < n; i++)
//     {
//         if (arr[i] > par_max)
//             par_max = arr[i];
//     }

//     #pragma omp parallel for reduction(+:par_sum)
//     for (int i = 0; i < n; i++)
//     {
//         par_sum += arr[i];
//     }

//     par_avg = (double)par_sum / n;

//     end = omp_get_wtime();

//     cout << "\nParallel Results:\n";
//     cout << "Minimum = " << par_min << endl;
//     cout << "Maximum = " << par_max << endl;
//     cout << "Sum = " << par_sum << endl;
//     cout << "Average = " << par_avg << endl;

//     cout << "Execution Time: "
//          << end - start << " seconds\n";

//     return 0;
// }


// g++ -fopenmp reduction.cpp -o reduction

// ./reduction

// Enter number of elements: 5
// Enter elements:
// 10 20 30 40 50