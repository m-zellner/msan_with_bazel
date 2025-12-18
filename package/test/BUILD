load("@rules_cc//cc:defs.bzl", "cc_test")

cc_test(
    name = "lib",
    srcs = ["test_lib.cpp"],
    deps = [
        "//package:lib",
        "@googletest//:gtest",
        "@googletest//:gtest_main",
    ]
)