project('limine-meson',
        'c',
        version: '0.1',
        meson_version: '>= 1.1',
        default_options: ['warning_level=2', 'debug=true', 'c_std=gnu11'])

cc = meson.get_compiler('c')

target_arch = host_machine.cpu_family()
if (target_arch != 'x86_64')
  warning('Architectures other than x86_64 are not fully implemented and are prone to build errors.')
endif

inc = include_directories('include/arch/common', 'include/arch'/target_arch, 'include/kernel')

summary('Build target', target_arch, section: 'Build information')

# user controllable C flags.
# Check if this is a subproject (when used to build kernel modules)
if (meson.is_subproject())
  add_project_arguments('-pipe',
                     language : 'c')
else
  add_global_arguments('-pipe',
                     language : 'c')
endif

limine_proto = dependency('limine-protocol', required: true)
freestanding_hdrs = dependency('freestanding_hdrs', required: true)
nanoprintf = dependency('nanoprintf', required: true)
pkex = dependency('libpkex', required: true)

kincludes = declare_dependency(
  include_directories: inc
)
meson.override_dependency('kincludes', kincludes)

# build kernel executable.
subdir('src')
