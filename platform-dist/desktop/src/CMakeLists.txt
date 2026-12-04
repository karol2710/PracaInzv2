cmake_minimum_required(VERSION 3.19)
project(appv3 LANGUAGES CXX)

find_package(QT NAMES Qt6 REQUIRED COMPONENTS Core Widgets Network)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Widgets Network)

include(GNUInstallDirs)

qt_standard_project_setup()

qt_add_executable(appv3
    WIN32 MACOSX_BUNDLE
    clientinfoeditdialog.cpp clientinfoeditdialog.h clientinfoeditdialog.ui
    main.cpp
    platformconnection.cpp platformconnection.h
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    resourceeditdialog.h resourceeditdialog.cpp resourceeditdialog.ui
    login.h login.cpp login.ui
    podconfig.h podconfig.cpp podconfig.ui
    deploymentconfig.h deploymentconfig.cpp deploymentconfig.ui
    resourcejson.h resourceformbase.h resourceformbase.cpp resourceformfactory.h
    jobconfig.h jobconfig.cpp jobconfig.ui
    cronjobconfig.h cronjobconfig.cpp cronjobconfig.ui
    replicasetconfig.h replicasetconfig.cpp replicasetconfig.ui
    statefulsetconfig.h statefulsetconfig.cpp statefulsetconfig.ui
    configmapconfig.h configmapconfig.cpp configmapconfig.ui
    grpcrouteconfig.h grpcrouteconfig.cpp grpcrouteconfig.ui
    httprouteconfig.h httprouteconfig.cpp httprouteconfig.ui
    limitrangeconfig.h limitrangeconfig.cpp limitrangeconfig.ui
    persistentvolumeconfig.h persistentvolumeconfig.cpp persistentvolumeconfig.ui
    persistentvolumeclaimconfig.h persistentvolumeclaimconfig.cpp persistentvolumeclaimconfig.ui
    runtimeclassconfig.h runtimeclassconfig.cpp runtimeclassconfig.ui
    secretconfig.h secretconfig.cpp secretconfig.ui
    serviceconfig.h serviceconfig.cpp serviceconfig.ui
    volumeattributesclassconfig.h volumeattributesclassconfig.cpp volumeattributesclassconfig.ui
    verticalpodautoscalerconfig.h verticalpodautoscalerconfig.cpp verticalpodautoscalerconfig.ui
    horizontalpodautoscalerconfig.h horizontalpodautoscalerconfig.cpp horizontalpodautoscalerconfig.ui

)

target_link_libraries(appv3
    PRIVATE
        Qt${QT_VERSION_MAJOR}::Core
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::Network
)

if(WIN32)
    target_link_libraries(appv3 PRIVATE crypt32)
endif()

install(TARGETS appv3
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET appv3
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
