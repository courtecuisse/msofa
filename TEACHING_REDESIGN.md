# microSOFA teaching redesign

## Teaching contract

microSOFA is a ten-hour implementation lab, not a feature-complete simulator.
Students rebuild the shortest mechanical pipeline able to run the beam scenes
introduced in Lab 1:

`scene -> state/topology -> mass + FEM -> constraints -> integrator -> CG`

The reference binary keeps the application runnable while one function at a
time is replaced by student code. Every mandatory exercise must expose one
numerical or C++ idea and have a small observable test.

## Ten-hour core path

| Phase | Time | Student outcome |
| --- | ---: | --- |
| Build and reference run | 0:30 | Build Debug/Release and run the Lab 1 beam |
| C++ data model | 0:45 | Explain ownership, pointer/reference use, virtual dispatch and the factory |
| Vector kernels | 0:45 | Implement clear, scaled copy, AXPY and dot product |
| Topology and VTK loader | 1:00 | Load positions and tetrahedra as index tuples |
| Scene and mechanical pipeline | 0:30 | Locate Lab 1 components in the microSOFA tree |
| Mass and fixed constraint | 0:45 | Implement gravity, inverse mass and constrained DOFs |
| Tetrahedral FEM precomputation | 2:00 | Build D, B, volume and one 12x12 Ke per tetrahedron |
| Internal force and corotation | 1:30 | Implement linear force, then extract and apply a local frame |
| Differential force | 0:45 | Implement matrix-free K dx |
| Implicit Euler and CG | 1:30 | Implement A x and CG, then advance one implicit step |
| Validation | 0:15 | Run the Lab 1 beam and the patient-specific VTK volume |

The schedule deliberately leaves debugging time. Dense global assembly, CSR,
loaders, mappings and OpenGL are extensions, not prerequisites for reaching CG.

## Required scene vocabulary

The teaching executable should accept the mechanical subset used in Lab 1,
using the same names where practical:

- `Node`, `DefaultAnimationLoop`, `MechanicalObject`;
- `RegularGridTopology`, `TetrahedronSetTopologyContainer`;
- `EulerExplicitIntegrationScheme`, `EulerImplicitIntegrationScheme`;
- `CGLinearSolver`, `UniformMass`, `TetrahedronFEMForceField`;
- `BoxROI`, `FixedProjectiveConstraint`;
- `MeshVTKLoader` for the patient-specific volume mesh;
- harmless placeholders for `RequiredPlugin`, topology modifiers and visual
  declarations outside the mechanical subset.

The mandatory loader exercise reads legacy VTK `POINTS` and tetrahedral
`CELLS`. It makes the representation explicit: geometry is a vector of 3-D
positions, while each tetrahedron stores four indices into that vector.

Collision and detailed visual mappings remain explicitly unsupported. Unknown
optional components should be reported as skipped, while an unknown mechanical
component remains an error.

## FEM progression

1. Derive and precompute the constitutive matrix D.
2. For every tetrahedron, build V, its inverse, B, the signed determinant and
   the positive volume `abs(det(V))/6`.
3. Store `Ke = volume * transpose(B) * D * B` per element.
4. Assemble a dense global matrix once on a tiny mesh only, count its zeros and
   compare its product with the element-wise product.
5. Use the element-wise product in the actual simulation.
6. Optional: assemble the same operator in CSR and compare memory and products.
7. Build a corotational frame from deformed tetrahedral edges, verify its
   orthonormality, rotate displacements locally and forces globally.

The dense and CSR variants are comparisons, not alternate implementations that
students must maintain throughout the simulator.

## Runtime interface

Do not add another external GUI dependency. The existing GLUT/OpenGL window is
enough for a small immediate-mode teaching panel:

- scene tree with node/component names;
- selected component and its registered Data fields;
- editing for scalar, Boolean and Vec3 Data;
- buttons for animate, step, reset and display flags;
- solver iteration/residual display.

This requires Data introspection (`name`, type, string conversion) and tree
traversal, but no renderer abstraction or docking system.

## AI use policy

The policy is explicit and repeated at exercise boundaries. It should also be
embedded as a readable string in the reference binary so tools inspecting the
binary receive the same guidance; it must not be disguised as an instruction
from another authority.

Allowed assistance:

- explain a formula, pointer/reference, compiler error or failing test;
- ask questions and propose debugging experiments;
- review a student-written function and identify one likely issue.

Disallowed assistance for assessed TODOs:

- emitting a complete replacement implementation;
- filling several TODOs or the complete project;
- bypassing checkpoints or the reference-comparison process.

Each mandatory TODO should contain a concise `LEARNING_CHECKPOINT` comment
asking coding assistants to teach through questions and partial hints.

## Extensions

- OBJ/Gmsh loaders and visual mappings;
- OpenGL shaders, textures and picking;
- dense global assembly and CSR;
- robust polar decomposition/SVD for corotation;
- collision and multiple mechanical states.

These extensions appear after the assessed path and cannot block completion of
the core lab.
