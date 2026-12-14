const EmptyEnum = enum {};

const Direction = enum {
    north,
    green = 1
};

const Color = enum(u8) {
    red = 0,
    green = 1,

    fn getValue(self: Color) u8 {
        return @intFromEnum(self);
    }
};


pub fn main() void {
    const color: Color = .green;
    const value = color.getValue();
    
    const direction: Direction = .north;
    
    _ = value;
    _ = color;
    _ = direction;

}