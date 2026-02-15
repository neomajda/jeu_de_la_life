#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 64      
#define ITERS 20  //nb iterations

int compter_voisins(unsigned char *grid, int x, int y, int local_rows) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            int nx = x + i;
            int ny = (y + j + N) % N; 
            if (nx >= 0 && nx < local_rows + 2) {
                count += grid[nx * N + ny];
            }
        }
    }
    return count;
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int local_rows = N / size; 
    
    unsigned char *grid = calloc((local_rows + 2) * N, sizeof(unsigned char));
    unsigned char *new_grid = calloc((local_rows + 2) * N, sizeof(unsigned char));

    if (rank == 0) {
        grid[1 * N + 2] = 1; grid[2 * N + 3] = 1; grid[3 * N + 1] = 1;
        grid[3 * N + 2] = 1; grid[3 * N + 3] = 1;
    }

    MPI_File fh;
    MPI_File_open(MPI_COMM_WORLD, "simulation.bin", MPI_MODE_CREATE | MPI_MODE_WRONLY, MPI_INFO_NULL, &fh);

    for (int step = 0; step < ITERS; step++) {
        int up = (rank - 1 + size) % size;
        int down = (rank + 1) % size;

        MPI_Sendrecv(&grid[1 * N], N, MPI_CHAR, up, 0,
                     &grid[(local_rows + 1) * N], N, MPI_CHAR, down, 0,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                     
        MPI_Sendrecv(&grid[local_rows * N], N, MPI_CHAR, down, 1,
                     &grid[0 * N], N, MPI_CHAR, up, 1,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        for (int i = 1; i <= local_rows; i++) {
            for (int j = 0; j < N; j++) {
                int neighbors = compter_voisins(grid, i, j, local_rows);
                int current = grid[i * N + j];
                
                if (current == 1 && (neighbors == 2 || neighbors == 3)) new_grid[i * N + j] = 1;
                else if (current == 0 && neighbors == 3) new_grid[i * N + j] = 1;
                else new_grid[i * N + j] = 0;
            }
        }

        memcpy(grid, new_grid, (local_rows + 2) * N * sizeof(unsigned char));

        MPI_Offset offset = (step * N * N) + (rank * local_rows * N);
        MPI_File_write_at_all(fh, offset, &grid[1 * N], local_rows * N, MPI_CHAR, MPI_STATUS_IGNORE);
    }

    MPI_File_close(&fh);
    free(grid); free(new_grid);
    MPI_Finalize();
    return 0;
}