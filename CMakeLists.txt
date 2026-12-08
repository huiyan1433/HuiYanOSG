PROJECT(AppS)

#包含 AppH 自身的头文件目录
INCLUDE_DIRECTORIES(${CMAKE_SOURCE_DIR}/AppH/include)

#引入 libM 库的头文件目录
INCLUDE_DIRECTORIES(${CMAKE_SOURCE_DIR}/LibM/include)

#引入 libM 库目录（libM 输出在最外层的 build 文件夹）
LINK_DIRECTORIES(${CMAKE_SOURCE_DIR}/build)

enable_language(RC)
set(APP_ICON_RESOURCE "${OUT_DIR}/resourse/Images/app.rc")

add_executable(AppS
    src/main.cpp
    src/AppSwitch.cpp
    ${APP_ICON_RESOURCE}
)


target_link_libraries(AppS PRIVATE libM)

#包含头文件
SET(HEADER_PATH ${CMAKE_SOURCE_DIR}/AppH)
SET(TARGET_H
    ${HEADER_PATH}/include/AppSwitch.h
)

#包含源文件
SET(TARGET_SRC
    ${HEADER_PATH}/src/AppSwitch.cpp
)
