let x = 42
var y = 3.14
let hex = 0xFF
let scientific = 1.5e-10
let bigNumber = 1_000_000

// comment
let str = "Hello, World!" /* comment */ + "test"

class Test {
    func method() -> Bool {
        return (x > 10) && (y < 5.0) || true
    }
}

let array = [1, 2, 3, 0x1F]
let dict = ["key": 2.5, "key2": -45.67]

#if DEBUG
print("Debug mode")
#endif

let operators = (1 + 2) * 3 / 4 % 5
let range = 1...100
let optional: Int? = nil

let a = 0b1010 & 0b1100
let b = 6.022e23
let c = -123.456

let result = x + Int(y) * 2 - hex / 0xA