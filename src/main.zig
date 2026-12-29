const std = @import("std");
const Io = std.Io;

const powman = @import("powman");
const c = @import("c");

pub fn main(init: std.process.Init) !void {
    // This is appropriate for anything that lives as long as the process.
    const arena: std.mem.Allocator = init.arena.allocator();

    // Accessing command line arguments:
    const args = try init.minimal.args.toSlice(arena);
    for (args) |arg| {
        std.log.info("arg: {s}", .{arg});
    }

    // In order to do I/O operations need an `Io` instance.
    const io = init.io;
    var stdout_buffer: [1024]u8 = undefined;
    var stdout_file_writer: Io.File.Writer = .init(.stdout(), io, &stdout_buffer);
    const stdout_writer = &stdout_file_writer.interface;

    try powman.printStub(stdout_writer);

    var bootinfo: c.boot_info_t = std.mem.zeroes(c.boot_info_t);
    _ = c.get_boot_info(&bootinfo);
    c.print_boot_info(&bootinfo);
    c.free_boot_info(&bootinfo);

    try stdout_writer.flush(); // Don't forget to flush!
}
