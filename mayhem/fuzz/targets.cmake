# OpenEnroth fuzz targets (mayhem integration). Each harness is linked twice: with $LIB_FUZZING_ENGINE
# (the fuzzer) and with $STANDALONE_FUZZ_MAIN (the run-once reproducer, compiled as C).
set(OE_FUZZ_DIR "${OE_MAYHEM_FUZZ_DIR}")
set(OE_FUZZ_ENGINE "$ENV{LIB_FUZZING_ENGINE}")
set(OE_FUZZ_STANDALONE_MAIN "$ENV{STANDALONE_FUZZ_MAIN}")
separate_arguments(OE_FUZZ_ENGINE)

function(oe_fuzz_target name)
    add_executable(${name} "${OE_FUZZ_DIR}/${name}.cpp" "${OE_FUZZ_DIR}/../lsan_off.cc")
    target_link_libraries(${name} PRIVATE ${ARGN})
    target_link_options(${name} PRIVATE ${OE_FUZZ_ENGINE})
    add_executable(${name}-standalone "${OE_FUZZ_DIR}/${name}.cpp" "${OE_FUZZ_DIR}/../lsan_off.cc"
                   "${OE_FUZZ_STANDALONE_MAIN}")
    set_source_files_properties("${OE_FUZZ_STANDALONE_MAIN}" PROPERTIES LANGUAGE C)
    target_link_libraries(${name}-standalone PRIVATE ${ARGN})
    add_dependencies(oe_fuzz ${name} ${name}-standalone)
endfunction()

add_custom_target(oe_fuzz)
oe_fuzz_target(fuzz_lod_reader library_lod library_lod_formats)
oe_fuzz_target(fuzz_lod_compressed library_lod_formats)
oe_fuzz_target(fuzz_lod_image library_lod_formats library_image)
oe_fuzz_target(fuzz_lod_sprite library_lod_formats)
oe_fuzz_target(fuzz_lod_font library_lod_formats)
oe_fuzz_target(fuzz_snd_reader library_snd)
oe_fuzz_target(fuzz_vid_reader library_vid)
oe_fuzz_target(fuzz_pcx_decode library_image)
oe_fuzz_target(fuzz_png_decode library_image PNG::PNG)
oe_fuzz_target(fuzz_lodtool_convert library_magic library_lod_formats library_image PNG::PNG)
oe_fuzz_target(fuzz_config_load library_config library_logger)
oe_fuzz_target(fuzz_preprocess library_preprocessor library_filesystem_memory)

# Engine-level parsers (maps, save games, evt scripts, data tables). They link the `engine` libs, which pull in
# LuaJIT; its build-time host tools minilua/buildvm are not fuzzed code and trip UBSan while generating sources,
# so they are built unsanitized — the same thing upstream's own OE_USE_SANITIZERS build does
# (thirdparty/CMakeLists.txt). Everything that ends up in a fuzzer keeps $SANITIZER_FLAGS.
foreach(tool minilua buildvm)
    if(TARGET ${tool})
        target_compile_options(${tool} PRIVATE -fno-sanitize=all)
        target_link_options(${tool} PRIVATE -fno-sanitize=all)
    endif()
endforeach()
oe_fuzz_target(fuzz_save_game engine_serialization)
oe_fuzz_target(fuzz_map_indoor engine_serialization library_lod_formats)
oe_fuzz_target(fuzz_map_outdoor engine_serialization library_lod_formats)
oe_fuzz_target(fuzz_evt_program engine_events)
oe_fuzz_target(fuzz_data_tables engine_serialization)
