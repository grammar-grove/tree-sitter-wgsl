const PI: f32 = 3.14159;
//    ^ definition.constant
alias Color = vec3<f32>;
//    ^ definition.type
struct Light { power: f32, }
//     ^ definition.class
//             ^ definition.field
@group(0) @binding(0) var<uniform> sun: Light;
//                                 ^ definition.variable
override scale: f32 = 1.0;
//       ^ definition.constant
fn main() { lambert(sun); }
// ^ definition.function
//          ^ reference.call
