include("E:/studia/Sem 7/Praca new/Aplikacja/PracaInzv2/platform-dist/desktop/src/build/Desktop_Qt_6_12_0_MinGW_64_bit_Release/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/appv3-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase")

qt6_deploy_runtime_dependencies(
    EXECUTABLE "E:/studia/Sem 7/Praca new/Aplikacja/PracaInzv2/platform-dist/desktop/src/build/Desktop_Qt_6_12_0_MinGW_64_bit_Release/appv3.exe"
    GENERATE_QT_CONF
)
