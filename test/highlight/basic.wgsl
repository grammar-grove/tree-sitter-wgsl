// comment
// <- comment
requires readonly_and_readwrite_storage_textures;
// <- keyword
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
var<storage> d: array<vec4<f32>>;
//  ^ storageclass
//              ^ type.builtin
//                   ^ punctuation.bracket
fn g(p: ptr<function, f32, read_write>, q: ptr<private, L>) {}
//          ^ storageclass
//                    ^ type.builtin
//                         ^ type.qualifier
//                                                      ^ type
var t: texture_storage_2d<rgba8unorm, write>;
//                        ^ keyword
//                                    ^ type.qualifier
var a: array<L, N>;
//           ^ type
//              ^ variable
const z = vec3<f32>(array<L, 4>());
//             ^ type.builtin
//                        ^ type
fn h() { debugPrintf("id %u", 1u); }
//                   ^ string
