# C2 High Performance Computing Coursework

This project was to optimise and parallelise code written by Copilot which simulates heat diffusion.

Author: Panos Antonopoulos (University of Cambridge)

## Information

The structure of this repository is as follows:

* The `single_thread_optimisation` folder which includes the header and implementation files of different single thread optimisation methods. Within this directory is a `timings` folder which contain files to implement performance testing by visualising the progression of the optimisations used and comparing each with the original baseline code.

* The `mpi_domain_decomposition` folder which includes the header and implementation files to use Message Passing Interface (MPI) to parallelise the code. Within this directory is a `mpi_timings` folder which contain files that visualise the scaling of the code with the number of MPI ranks used on a MacBook Air M2.

* The `openmp_implementation` folder which includes the header and implementation files to use OpenMP to parallelise the code. Within this directory is a `omp_timings` folder which contain files that visualise the scaling of the code with the number of OpenMP threads used.

* The `documentation` folder which includes the Doxygen configuration file to automatically build the documentation for the code in this repository. To generate the documentation, please run `doxygen -g doxygen.config` from within the `documentation` directory. The documentation will be located in `./documentation/docs/html/index.html`.

* The `csd3_submission_scripts` folder which contains the submission scripts for the `single_thread_optimisation`, `mpi_domain_decomposition`, and `openmp_implementation` code to be run on CSD3. 

* The `requirements.txt` file which contains the Python packages used in the project's Jupyter notebooks. To use this, please make a new virtual environment and use it to run the command `pip install -r requirements.txt`

* The `report` folder which contains the project report

## Notes

* If cloning this repository to run code on CSD3 using the provided submission scripts, please comment out these lines `outputFile << std::fixed << std::setprecision(6);` from the `main.cpp` files.

* If cloning this repository to run the OpenMP code on CSD3 using the provided submission script, a few modifications must be made to the OpenMP `CMakeLists.txt` file. Please remove the `set()` lines that reference `homebrew` and include the following two lines: `find_package(OpenMP REQUIRED)` and `target_link_libraries(heat_diffusion OpenMP::OpenMP_CXX)`. Additionally, please modify the `use_omp.cpp` file to just use `#pragma omp parallel for` instead of `#pragma omp parallel for collapse(2)`. For further details on why these changes are made, please see the report. 

* Please compile and run the testing `.cpp` files using the C++17 standard.