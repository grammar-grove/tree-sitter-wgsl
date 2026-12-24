// comment
// <- comment
const half = 0.5;
// <- keyword
//    ^ variable
//           ^ float
alias Color = vec3<f32>;
// <- keyword
const_assert 1 < 2;
// <- keyword
struct Light {
//     ^ structure
    power: f32,
//  ^ field
//         ^ type.builtin
}
fn lambert(n: f32) -> f32 {
// <- keyword.function
// ^ function
//         ^ parameter
    return max(n, 0.0);
//  ^ keyword.return
//         ^ function.call
}
requires readonly_and_readwrite_storage_textures;
// <- keyword
var<storage> d: array<vec4<f32>>;
//  ^ storageclass
//              ^ type.builtin
//                   ^ punctuation.bracket
