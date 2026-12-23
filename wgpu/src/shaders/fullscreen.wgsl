// Fullscreen triangle shader (no vertex buffer required).
//
// Three oversized vertices cover clip space [-1, 1] x [-1, 1]:
//   vertex 0: (-1, -1) -> uv (0, 0)
//   vertex 1: ( 3, -1) -> uv (2, 0)
//   vertex 2: (-1,  3) -> uv (0, 2)
// The GPU clips the triangle to the viewport, giving smooth UVs in [0, 1]^2.

struct VertexOut {
    @builtin(position) clip_pos: vec4<f32>,
    @location(0) uv: vec2<f32>,
};

@vertex
fn vs_main(@builtin(vertex_index) vid: u32) -> VertexOut {
    let x = f32((vid & 1u) << 2u) - 1.0;
    let y = f32((vid & 2u) << 1u) - 1.0;

    var out: VertexOut;
    out.clip_pos = vec4<f32>(x, y, 0.0, 1.0);
    out.uv = vec2<f32>(0.5 * (x + 1.0), 0.5 * (1.0 - y));
    return out;
}

@fragment
fn fs_main(in: VertexOut) -> @location(0) vec4<f32> {
    // Milestone 1: visualize normalized screen coordinates (UVs).
    // In Milestone 3 we'll sample the gravity-basins compute buffer here.
    return vec4<f32>(in.uv.x, in.uv.y, 0.35, 1.0);
}
