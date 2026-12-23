include(FetchContent)

FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
)

FetchContent_Declare(fmt
    GIT_REPOSITORY https://github.com/fmtlib/fmt.git
)

FetchContent_Declare(googletest_mai
    GIT_REPOSITORY https://gitlab.mai.ru/mirrors/googletest.git
)

FetchContent_Declare(json GIT_REPOSITORY
        https://github.com/nlohmann/json.git
)