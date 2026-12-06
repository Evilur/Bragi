ADD_COMPILE_OPTIONS(
    -xc++
    -flto=auto
    -march=native
    -mtune=native
    -freflection
)

ADD_LINK_OPTIONS(
    -flto=auto
    -march=native
    -mtune=native
)
