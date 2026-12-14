const Rectangle = struct {
    width: u32,
    height: u32,

    fn area(self: Rectangle) u32 {
        return self.width * self.height;
    }
};

const Config = struct {
    port: u16 = 8080,
};

pub fn main() void {
    const conf1: Config = Config{};
    var conf2: Config = .{};

    _ = conf1;
    conf2.port = 127;

    const rect = Rectangle{
        .width = 10,
        .height = 20,
    };

    _ = rect.area();
}
