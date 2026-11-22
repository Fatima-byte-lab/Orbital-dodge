@echo off
for %%t in (dynamic_array settings logger vec3 sgp4_wrapper linked_list spatial_hash screener refine risk min_heap avl_tree sorting elementary_sorts decision_deadline tle_loader file_output graph safety_check avoidance rescreen benchmark) do (
  echo ===== %%t =====
  call test.bat %%t
)
