#include <iostream>
#include <vector>
#include <mpi.h>
#include <windows.h>

using namespace std;

// Константа для розміру масиву
const int ARRAY_SIZE = 5;

int main(int argc, char** argv) {
    SetConsoleOutputCP(1251);

    int mynode, totalnodes;
    const int ROOT_NODE = 0;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &totalnodes);
    MPI_Comm_rank(MPI_COMM_WORLD, &mynode);

    // ===================================================================
    // ЧАСТИНА 1: Паралельне обчислення суми (Вправа 1)
    // ===================================================================
    {
        int sum, startval, endval, accum;
        double start_time, end_time, execution_time;
        double time_on_one_node = 0.000150;

        MPI_Barrier(MPI_COMM_WORLD);
        start_time = MPI_Wtime();

        sum = 0;
        startval = 1000 * mynode / totalnodes + 1;
        endval = 1000 * (mynode + 1) / totalnodes;

        for (int i = startval; i <= endval; i++) {
            sum += i;
        }

        if (mynode != ROOT_NODE) {
            MPI_Send(&sum, 1, MPI_INT, ROOT_NODE, 1, MPI_COMM_WORLD);
        }
        else {
            for (int j = 1; j < totalnodes; j++) {
                MPI_Recv(&accum, 1, MPI_INT, j, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                sum += accum;
            }
        }

        MPI_Barrier(MPI_COMM_WORLD);
        end_time = MPI_Wtime();
        execution_time = end_time - start_time;

        if (mynode == ROOT_NODE) {
            cout << "--- ЗАВДАННЯ 1: ОБЧИСЛЕННЯ СУМИ ---" << endl;
            cout << "Кількість вузлів: " << totalnodes << endl;
            cout << "Сума чисел від 1 до 1000: " << sum << endl;
            cout << "Час виконання: " << execution_time << " секунд" << endl;
            if (totalnodes > 1) {
                double speedup = time_on_one_node / execution_time;
                cout << "Прискорення: " << speedup << "x" << endl;
            }
            cout << "-------------------------------------" << endl << endl;
        }
    }

    MPI_Barrier(MPI_COMM_WORLD);

    // ===================================================================
    // ЧАСТИНА 2: Передача масивів на головний вузол (Вправа 2)
    // ===================================================================
    {
        if (mynode == ROOT_NODE) {
            cout << "--- ЗАВДАННЯ 2: ЗБІР МАСИВІВ ---" << endl;
        }

        vector<int> buffer(ARRAY_SIZE);

        if (mynode != ROOT_NODE) {
            for (int i = 0; i < ARRAY_SIZE; i++) {
                buffer[i] = mynode;
            }
            MPI_Send(buffer.data(), ARRAY_SIZE, MPI_INT, ROOT_NODE, 2, MPI_COMM_WORLD);
        }
        else {
            vector<int> receive_buffer(ARRAY_SIZE);
            for (int sender_node = 1; sender_node < totalnodes; sender_node++) {
                MPI_Recv(receive_buffer.data(), ARRAY_SIZE, MPI_INT, sender_node, 2, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                cout << "Вузол " << mynode << " отримав масив від вузла " << sender_node << endl;
            }
            cout << "----------------------------------" << endl;
        }
    }

    MPI_Finalize();
    return 0;
}