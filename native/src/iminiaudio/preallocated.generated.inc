if(name=="ma_biquad_init_preallocated") {
auto v0=c.config<ma_biquad_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_biquad_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_biquad>();result=ma_biquad_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_biquad>(std::move(object),[](ma_biquad* p){ma_biquad_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_bpf2_init_preallocated") {
auto v0=c.config<ma_bpf2_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_bpf2_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_bpf2>();result=ma_bpf2_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_bpf2>(std::move(object),[](ma_bpf2* p){ma_bpf2_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_bpf_init_preallocated") {
auto v0=c.config<ma_bpf_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_bpf_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_bpf>();result=ma_bpf_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_bpf>(std::move(object),[](ma_bpf* p){ma_bpf_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_channel_converter_init_preallocated") {
auto v0=c.config<ma_channel_converter_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_channel_converter_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_channel_converter>();result=ma_channel_converter_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_channel_converter>(std::move(object),[](ma_channel_converter* p){ma_channel_converter_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_data_converter_init_preallocated") {
auto v0=c.config<ma_data_converter_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_data_converter_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_data_converter>();result=ma_data_converter_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_data_converter>(std::move(object),[](ma_data_converter* p){ma_data_converter_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_engine_node_init_preallocated") {
auto v0=c.config<ma_engine_node_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_engine_node_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_engine_node>();result=ma_engine_node_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_engine_node>(std::move(object),[](ma_engine_node* p){ma_engine_node_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=2;}
return status(result,"object",h);
}
if(name=="ma_gainer_init_preallocated") {
auto v0=c.config<ma_gainer_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_gainer_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_gainer>();result=ma_gainer_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_gainer>(std::move(object),[](ma_gainer* p){ma_gainer_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_hishelf2_init_preallocated") {
auto v0=c.config<ma_hishelf2_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_hishelf2_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_hishelf2>();result=ma_hishelf2_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_hishelf2>(std::move(object),[](ma_hishelf2* p){ma_hishelf2_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_hpf1_init_preallocated") {
auto v0=c.config<ma_hpf1_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_hpf1_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_hpf1>();result=ma_hpf1_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_hpf1>(std::move(object),[](ma_hpf1* p){ma_hpf1_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_hpf2_init_preallocated") {
auto v0=c.config<ma_hpf2_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_hpf2_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_hpf2>();result=ma_hpf2_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_hpf2>(std::move(object),[](ma_hpf2* p){ma_hpf2_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_hpf_init_preallocated") {
auto v0=c.config<ma_hpf_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_hpf_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_hpf>();result=ma_hpf_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_hpf>(std::move(object),[](ma_hpf* p){ma_hpf_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_job_queue_init_preallocated") {
auto v0=c.config<ma_job_queue_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_job_queue_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_job_queue>();result=ma_job_queue_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_job_queue>(std::move(object),[](ma_job_queue* p){ma_job_queue_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_linear_resampler_init_preallocated") {
auto v0=c.config<ma_linear_resampler_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_linear_resampler_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_linear_resampler>();result=ma_linear_resampler_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_linear_resampler>(std::move(object),[](ma_linear_resampler* p){ma_linear_resampler_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_loshelf2_init_preallocated") {
auto v0=c.config<ma_loshelf2_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_loshelf2_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_loshelf2>();result=ma_loshelf2_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_loshelf2>(std::move(object),[](ma_loshelf2* p){ma_loshelf2_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_lpf1_init_preallocated") {
auto v0=c.config<ma_lpf1_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_lpf1_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_lpf1>();result=ma_lpf1_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_lpf1>(std::move(object),[](ma_lpf1* p){ma_lpf1_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_lpf2_init_preallocated") {
auto v0=c.config<ma_lpf2_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_lpf2_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_lpf2>();result=ma_lpf2_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_lpf2>(std::move(object),[](ma_lpf2* p){ma_lpf2_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_lpf_init_preallocated") {
auto v0=c.config<ma_lpf_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_lpf_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_lpf>();result=ma_lpf_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_lpf>(std::move(object),[](ma_lpf* p){ma_lpf_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_node_init_preallocated") {
auto v0=c.pointer<ma_node_graph>(c.arg(0));
auto v1=c.config<ma_node_config>(c.arg(1));
auto v2=c.pointer<Memory>(c.arg(2));
size_t required=0;
auto result=ma_node_get_heap_size(v0,v1,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v2->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v2->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_node_base>();result=ma_node_init_preallocated(v0,v1,v2->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_node_base>(std::move(object),[](ma_node_base* p){ma_node_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=2;}
return status(result,"object",h);
}
if(name=="ma_noise_init_preallocated") {
auto v0=c.config<ma_noise_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_noise_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_noise>();result=ma_noise_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_noise>(std::move(object),[](ma_noise* p){ma_noise_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=1;}
return status(result,"object",h);
}
if(name=="ma_notch2_init_preallocated") {
auto v0=c.config<ma_notch2_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_notch2_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_notch2>();result=ma_notch2_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_notch2>(std::move(object),[](ma_notch2* p){ma_notch2_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_peak2_init_preallocated") {
auto v0=c.config<ma_peak2_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_peak2_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_peak2>();result=ma_peak2_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_peak2>(std::move(object),[](ma_peak2* p){ma_peak2_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_resampler_init_preallocated") {
auto v0=c.config<ma_resampler_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_resampler_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_resampler>();result=ma_resampler_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_resampler>(std::move(object),[](ma_resampler* p){ma_resampler_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_slot_allocator_init_preallocated") {
auto v0=c.config<ma_slot_allocator_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_slot_allocator_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_slot_allocator>();result=ma_slot_allocator_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_slot_allocator>(std::move(object),[](ma_slot_allocator* p){ma_slot_allocator_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_spatializer_init_preallocated") {
auto v0=c.config<ma_spatializer_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_spatializer_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_spatializer>();result=ma_spatializer_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_spatializer>(std::move(object),[](ma_spatializer* p){ma_spatializer_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
if(name=="ma_spatializer_listener_init_preallocated") {
auto v0=c.config<ma_spatializer_listener_config>(c.arg(0));
auto v1=c.pointer<Memory>(c.arg(1));
size_t required=0;
auto result=ma_spatializer_listener_get_heap_size(v0,&required);
if(result!=MA_SUCCESS)return status(result,"object",0);if(v1->bytes.size()<required)throw BindingError("Preallocated heap is too small");
if(required && reinterpret_cast<std::uintptr_t>(v1->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");
auto object=std::make_unique<ma_spatializer_listener>();result=ma_spatializer_listener_init_preallocated(v0,v1->bytes.data(),object.get());
Handle h=0;if(result==MA_SUCCESS) {h=c.adopt<ma_spatializer_listener>(std::move(object),[](ma_spatializer_listener* p){ma_spatializer_listener_uninit(p,nullptr);});c.runtime.registry.inspect(h).capabilities=0;}
return status(result,"object",h);
}
