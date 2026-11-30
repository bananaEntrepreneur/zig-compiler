const direction = enum {
    North,
    East,
    South,
    West,
};

const Color = enum(u8) {
    Red = 0,
    Green = 8,
    Blue = 255,
};

const Rectangle = struct {
    width: u8,
    height: u8,
    color: Color = Color.Red,
    direction: direction,

    pub fn area(self: Rectangle) u8 {
        return self.width * self.height;
    }

    fn isSquare(self: Rectangle) bool {
        return self.width == self.height;
    }
};

fn checkSquare(rectangle: Rectangle) !void {
    if (!rectangle.isSquare()) return error.NotSquare;
}

pub fn main() !void {
    var rectangle = Rectangle{
        .width = 6,
        .height = 4,
        .direction = .North,
    };

    while (rectangle.width > rectangle.height) rectangle.width -= 1;

    while (rectangle.height < 6) : (rectangle.height += 1) rectangle.width += 1;

    while (rectangle.width > 3) : (try checkSquare(rectangle)) {
        rectangle.width -= 1;
        rectangle.height -= 1;
    }

    if (rectangle.area() != 9) return error.UnexpectedArea;
}
