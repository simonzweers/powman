const std = @import("std");

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});
    const mod = b.addModule("powman", .{
        .root_source_file = b.path("src/root.zig"),
        .target = target,
    });

    const cflags = .{ "-std=c23", "-Wall", "-Wextra" };
    const translate = b.addTranslateC(.{
        .root_source_file = b.path("bootsel/bootsel.h"),
        .target = target,
        .optimize = optimize,
        .link_libc = true,
    });

    const exe = b.addExecutable(.{
        .name = "powman",
        .root_module = b.createModule(.{
            .root_source_file = b.path("src/main.zig"),
            .target = target,
            .optimize = optimize,
            .imports = &.{
                .{ .name = "powman", .module = mod },
                .{ .name = "c", .module = translate.createModule() },
            },
        }),
    });
    exe.root_module.addCSourceFile(.{
        .file = b.path("bootsel/bootsel.c"),
        .flags = &cflags,
    });
    exe.root_module.addCSourceFile(.{
        .file = b.path("bootsel/utils.c"),
        .flags = &cflags,
    });
    exe.root_module.linkSystemLibrary("efivar", .{});

    b.installArtifact(exe);

    b.installArtifact(exe);

    const run_step = b.step("run", "Run the app");

    const run_cmd = b.addRunArtifact(exe);
    run_step.dependOn(&run_cmd.step);

    run_cmd.step.dependOn(b.getInstallStep());

    run_cmd.addPassthruArgs();

    const mod_tests = b.addTest(.{
        .root_module = mod,
    });

    const run_mod_tests = b.addRunArtifact(mod_tests);

    const exe_tests = b.addTest(.{
        .root_module = exe.root_module,
    });

    const run_exe_tests = b.addRunArtifact(exe_tests);

    const test_step = b.step("test", "Run tests");
    test_step.dependOn(&run_mod_tests.step);
    test_step.dependOn(&run_exe_tests.step);
}
