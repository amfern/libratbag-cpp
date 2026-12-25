"Define C++ linter aspects"

load("@rules_lint//lint:buildifier.bzl", "lint_buildifier_aspect")
load("@rules_lint//lint:clang_tidy.bzl", "lint_clang_tidy_aspect")
load("@rules_lint//lint:cppcheck.bzl", "lint_cppcheck_aspect")
load("@rules_lint//lint:lint_test.bzl", "lint_test")

buildifier = lint_buildifier_aspect(
    binary = Label("@buildifier_prebuilt//:buildifier"),
)

buildifier_test = lint_test(aspect = buildifier)

clang_tidy = lint_clang_tidy_aspect(
    binary = Label(":clang_tidy"),
    configs = [
        Label(".clang-tidy"),
    ],
    lint_target_headers = True,
    angle_includes_are_system = False,
    verbose = False,
)

clang_tidy_test = lint_test(aspect = clang_tidy)

cppcheck = lint_cppcheck_aspect(
    binary = Label(":cppcheck"),
    verbose = True,
)

cppcheck_test = lint_test(aspect = cppcheck)
