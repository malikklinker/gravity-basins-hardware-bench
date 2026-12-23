#[repr(C)]
#[derive(Copy, Clone, Debug, Default, bytemuck::Pod, bytemuck::Zeroable)]
pub struct Params {
    pub gravitational_constant: f32,
    pub epsilon: f32,
    pub gamma: f32,
    pub dt: f32,
    pub capture_radius: f32,
    pub capture_speed: f32,
    pub max_steps: u32,
    pub _padding: u32, // Ensures 16-byte alignment
}

#[repr(C)]
#[derive(Copy, Clone, Debug, Default, bytemuck::Pod, bytemuck::Zeroable)]
pub struct Attractor {
    pub pos: [f32; 2],
    pub mass: f32,
    pub _padding: u32, // Pads 12 bytes -> 16 bytes to match WGSL vec2<f32> alignment
}

fn main() {
    let mut desc = wgpu::InstanceDescriptor::new_without_display_handle();

    desc.backends = wgpu::Backends::VULKAN;
    let instance = wgpu::Instance::new(desc)
}
