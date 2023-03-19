void *allocate_page();
void dealloc_page(void* ptr);
void init_page_allocator(uint32_t kernel_size, uint32_t RAM_size);
