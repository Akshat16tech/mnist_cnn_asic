# Tool versions behind the s2b layout of record, 2026-11-26

Run p119_final_t1550_s2b holds steps 02 to 23, antenna check to LVS (excerpts/step_commands_first_line.tsv). Its synthesis netlist a0bf2e08 was written by p119_final_t1550 on 2026-10-28 (excerpts/synth_run.txt).

| tool | version | called as | source |
|---|---|---|---|
| Yosys | 0.46 (git sha1 e97731b9dda91fa5fa53ed87df7c34163ba59a41, clang++ 17.0.6) | /usr/local/bin/yosys, run in the openlane2 2.3.10 image | excerpts/synth_run.txt |
| OpenROAD | ad808fd83c0766ab5e0401381d56d485e92b2845 | openroad -no_splash (8 steps) | SPEF header, excerpts/banner_search.txt |
| OpenSTA | 2.6.0 | sta (11-openroad-stapostpnr) | SDF header, excerpts/banner_search.txt |
| Magic | 8.3 revision 489 | magic (3 steps) | excerpts/banner_search.txt |
| Netgen | 1.5.322 | netgen (23-netgen-lvs) | excerpts/log_banners.tsv |
| KLayout | 0.29.8 on the host (klayout -v, read on 2026-11-26); no version line in the run logs | klayout (19), python3 (14), ruby (17) | excerpts/host_versions.txt |

The synthesis banner is the clang++ 17.0.6 build of the image (excerpts/image_versions.txt); the host's own Yosys is 0.65+57 (excerpts/native_yosys.txt). When synthesis ran, /usr/local/bin/yosys was the file kept here as wrappers/usr_local_bin_yosys (sha256 a4be6f54, dated 2026-06-19), which runs ghcr.io/efabless/openlane2:2.3.10. That tag resolves to image sha256:4af990095a90 with RepoDigest sha256:37c3bd4e (excerpts/image_inspect.txt), the digest that scripts/tools/yosys_docker_wrapper.sh pins.

On 2026-11-26 scripts/tools/yosys_docker_wrapper.sh (efe35b3b) was installed as /usr/local/bin/yosys and the earlier file moved to /usr/local/bin/yosys.wrapper_2026-06-19 (wrappers/after_swap.sha256). With it, yosys -V runs the host's 0.65+57 and yosys -y runs the image's Yosys 0.46 (excerpts/native_yosys.txt).
