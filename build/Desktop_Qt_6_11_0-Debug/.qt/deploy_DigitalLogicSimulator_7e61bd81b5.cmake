include("/home/georgin/DigitalLogicSimulator/build/Desktop_Qt_6_11_0-Debug/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/DigitalLogicSimulator-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase")

qt6_deploy_runtime_dependencies(
    EXECUTABLE "/home/georgin/DigitalLogicSimulator/build/Desktop_Qt_6_11_0-Debug/DigitalLogicSimulator"
    GENERATE_QT_CONF
)
