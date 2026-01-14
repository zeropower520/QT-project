cmake_minimum_required(VERSION 3.16)

project(MedicalSystem VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql Network)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appMedicalSystem
    main.cpp
    src/database/DatabaseManager.cpp
    src/models/PatientModel.cpp
    src/models/DoctorModel.cpp
    src/models/DepartmentModel.cpp
    src/models/MedicalRecordModel.cpp
    src/models/MedicineModel.cpp
    src/models/AppointmentModel.cpp
    src/managers/PatientManager.cpp
    src/managers/DoctorManager.cpp
    src/managers/MedicalRecordManager.cpp
    src/managers/MedicineManager.cpp
    src/managers/AppointmentManager.cpp
    src/workers/StatisticsWorker.cpp
    src/network/NetworkManager.cpp
    src/utils/FileExporter.cpp
    src/ui/MainWindow.cpp
    src/ui/PatientWidget.cpp
    src/ui/DoctorWidget.cpp
    src/ui/MedicalRecordWidget.cpp
    src/ui/MedicineWidget.cpp
    src/ui/AppointmentWidget.cpp
    src/ui/StatisticsWidget.cpp
)

set_target_properties(appMedicalSystem PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_include_directories(appMedicalSystem
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(appMedicalSystem
    PRIVATE Qt6::Widgets Qt6::Sql Qt6::Network
)

include(GNUInstallDirs)
install(TARGETS appMedicalSystem
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
