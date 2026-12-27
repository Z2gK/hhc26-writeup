import * as THREE from "three";
import { OrbitControls } from "three/addons/controls/OrbitControls.js";

const canvas = document.getElementById("gameCanvas");
const levelsInput = document.getElementById("levels");
const startBtn = document.getElementById("startBtn");
const timerValue = document.getElementById("timerValue");
const keypadButtons = Array.from(document.querySelectorAll(".mobile-keypad [data-move]"));

const renderer = new THREE.WebGLRenderer({ canvas, antialias: true });
renderer.setPixelRatio(Math.min(window.devicePixelRatio, 2));
renderer.setSize(window.innerWidth, window.innerHeight);
renderer.shadowMap.enabled = true;
renderer.shadowMap.type = THREE.PCFSoftShadowMap;

const scene = new THREE.Scene();
scene.background = new THREE.Color(0x6f8fae);
scene.fog = new THREE.Fog(0x6f8fae, 28, 95);

const camera = new THREE.PerspectiveCamera(
  55,
  window.innerWidth / window.innerHeight,
  0.1,
  1000
);
camera.position.set(9, 9, 11);

const orbitControls = new OrbitControls(camera, renderer.domElement);
orbitControls.enableDamping = true;
orbitControls.dampingFactor = 0.05;
orbitControls.target.set(0, 1.7, 0);

const hemiLight = new THREE.HemisphereLight(0xeef7ff, 0xa8bfce, 1.05);
scene.add(hemiLight);

const dirLight = new THREE.DirectionalLight(0xf2f9ff, 1.2);
dirLight.position.set(12, 18, 10);
dirLight.castShadow = true;
dirLight.shadow.mapSize.set(1024, 1024);
dirLight.shadow.camera.left = -25;
dirLight.shadow.camera.right = 25;
dirLight.shadow.camera.top = 25;
dirLight.shadow.camera.bottom = -25;
scene.add(dirLight);

const fillLight = new THREE.DirectionalLight(0xadc9df, 0.45);
fillLight.position.set(-16, 10, -14);
scene.add(fillLight);

const ground = new THREE.Mesh(
  new THREE.PlaneGeometry(80, 80),
  new THREE.MeshStandardMaterial({
    color: 0xeaf5ff,
    roughness: 0.98,
    metalness: 0.02,
  })
);
ground.rotation.x = -Math.PI / 2;
const groundY = -0.65;
ground.position.y = groundY;
ground.receiveShadow = true;
scene.add(ground);

const groundTopTexture = new THREE.TextureLoader().load("./assets/translucent-texture.jpg");
groundTopTexture.colorSpace = THREE.SRGBColorSpace;
groundTopTexture.wrapS = THREE.ClampToEdgeWrapping;
groundTopTexture.wrapT = THREE.ClampToEdgeWrapping;
groundTopTexture.repeat.set(1, 1);
groundTopTexture.minFilter = THREE.LinearMipmapLinearFilter;
groundTopTexture.magFilter = THREE.LinearFilter;
groundTopTexture.anisotropy = renderer.capabilities.getMaxAnisotropy();
ground.material.map = groundTopTexture;
ground.material.needsUpdate = true;

const undersideTextureLoader = new THREE.TextureLoader();
undersideTextureLoader.setCrossOrigin("anonymous");

const undersideMaterial = new THREE.MeshBasicMaterial({
  color: 0xffffff,
  side: THREE.FrontSide,
  transparent: true,
  opacity: 0,
});

const undersidePlane = new THREE.Mesh(new THREE.PlaneGeometry(120, 120), undersideMaterial);
undersidePlane.rotation.x = Math.PI / 2;
undersidePlane.position.y = groundY - 0.02;
undersidePlane.visible = true;
scene.add(undersidePlane);

undersideTextureLoader.load(
  "./assets/underneath.jpg",
  (texture) => {
    texture.colorSpace = THREE.SRGBColorSpace;
    texture.wrapS = THREE.ClampToEdgeWrapping;
    texture.wrapT = THREE.ClampToEdgeWrapping;
    texture.minFilter = THREE.LinearMipmapLinearFilter;
    texture.magFilter = THREE.LinearFilter;
    undersideMaterial.map = texture;
    undersideMaterial.needsUpdate = true;
  }
);

const pyramidGroup = new THREE.Group();
const piecesGroup = new THREE.Group();
scene.add(pyramidGroup);
scene.add(piecesGroup);

const pieceMeshes = [];
const slotMeshes = [];
const raycaster = new THREE.Raycaster();
const pointer = new THREE.Vector2();
const cameraForwardOnPlane = new THREE.Vector3();
const moveToward = new THREE.Vector3();
const moveRight = new THREE.Vector3();
let selectedPiece = null;
let currentLevels = 4;
let gameTimerId = null;
let countdownIntervalId = null;
let gameDeadlineMs = 0;
let gameFinished = false;
let gameRunId = 0;
let gameStartMs = 0;
const RESULT_SIGNING_KEY = "Pr377ySur37hisIsS3cur3";

const cubeSize = 1;
const spacing = 1.15;
const keyMoveStep = spacing * 0.2;
const verticalMoveStep = spacing * 0.2;
const snapDistance = spacing * 0.46;
const minPieceY = groundY + cubeSize * 0.5;
const slotEmptyOpacity = 0.18;
const slotFilledOpacity = 0.05;
const undersideFadeDuration = 0.3;

const blockTexture = new THREE.TextureLoader().load("./assets/block-texture.jpg");
blockTexture.colorSpace = THREE.SRGBColorSpace;
blockTexture.wrapS = THREE.ClampToEdgeWrapping;
blockTexture.wrapT = THREE.ClampToEdgeWrapping;
blockTexture.minFilter = THREE.LinearMipmapLinearFilter;
blockTexture.magFilter = THREE.LinearFilter;
blockTexture.anisotropy = renderer.capabilities.getMaxAnisotropy();

// One cube geometry shared by every slot and piece. Building a fresh
// BoxGeometry per cube (hundreds at high floor counts) wastes memory and
// upload time; the geometry is stateless so a single instance is safe to reuse.
const sharedCubeGeometry = new THREE.BoxGeometry(cubeSize, cubeSize, cubeSize);

function forEachPieceMaterial(piece, callback) {
  const materials = Array.isArray(piece?.material) ? piece.material : [piece?.material];
  materials.filter(Boolean).forEach(callback);
}

function setPieceEmissive(piece, colorHex) {
  const emissiveColor = new THREE.Color(colorHex);
  forEachPieceMaterial(piece, (material) => {
    if (material.emissive) {
      material.emissive.copy(emissiveColor);
    }
  });
}

function setPieceSurfaceProps(piece, roughness, metalness) {
  forEachPieceMaterial(piece, (material) => {
    if (typeof material.roughness === "number") {
      material.roughness = roughness;
    }
    if (typeof material.metalness === "number") {
      material.metalness = metalness;
    }
  });
}

function createFloorLabelTexture(floorNumber) {
  const size = 256;
  const canvas = document.createElement("canvas");
  canvas.width = size;
  canvas.height = size;
  const context = canvas.getContext("2d");

  context.clearRect(0, 0, size, size);
  context.fillStyle = "rgba(245, 252, 255, 0.88)";
  context.beginPath();
  context.roundRect(size * 0.18, size * 0.18, size * 0.64, size * 0.64, size * 0.12);
  context.fill();

  context.strokeStyle = "rgba(90, 140, 175, 0.75)";
  context.lineWidth = 8;
  context.stroke();

  context.fillStyle = "rgba(34, 78, 116, 0.95)";
  context.font = "bold 132px Arial";
  context.textAlign = "center";
  context.textBaseline = "middle";
  context.fillText(String(floorNumber), size / 2, size / 2 + 6);

  const texture = new THREE.CanvasTexture(canvas);
  texture.anisotropy = renderer.capabilities.getMaxAnisotropy();
  texture.needsUpdate = true;
  return texture;
}

// Floor labels only vary by their number, so there are at most `levels`
// distinct labels. Cache one texture+material per floor number (and share a
// single plane geometry) instead of generating a 256x256 canvas texture for
// every cube — at 9 floors that was 285 canvas textures created up front.
const sharedLabelGeometry = new THREE.PlaneGeometry(0.62, 0.62);
const floorLabelMaterialCache = new Map();

function getFloorLabelMaterial(floorNumber) {
  let material = floorLabelMaterialCache.get(floorNumber);
  if (!material) {
    material = new THREE.MeshBasicMaterial({
      map: createFloorLabelTexture(floorNumber),
      transparent: true,
      depthWrite: false,
    });
    floorLabelMaterialCache.set(floorNumber, material);
  }
  return material;
}

function createFloorLabelMesh(floorNumber) {
  const mesh = new THREE.Mesh(sharedLabelGeometry, getFloorLabelMaterial(floorNumber));
  mesh.position.set(0, cubeSize * 0.5 + 0.004, 0);
  mesh.rotation.x = -Math.PI / 2;
  mesh.renderOrder = 3;
  return mesh;
}

const snowCount = 700;
const snowArea = 95;
const snowTopY = 34;
const snowBottomY = groundY + 0.25;
const snowPositions = new Float32Array(snowCount * 3);
const snowSpeeds = new Float32Array(snowCount);
const snowDrift = new Float32Array(snowCount);

for (let i = 0; i < snowCount; i += 1) {
  const index = i * 3;
  snowPositions[index] = (Math.random() - 0.5) * snowArea;
  snowPositions[index + 1] = Math.random() * (snowTopY - snowBottomY) + snowBottomY;
  snowPositions[index + 2] = (Math.random() - 0.5) * snowArea;
  snowSpeeds[i] = 0.8 + Math.random() * 1.6;
  snowDrift[i] = (Math.random() - 0.5) * 0.6;
}

const snowGeometry = new THREE.BufferGeometry();
snowGeometry.setAttribute("position", new THREE.BufferAttribute(snowPositions, 3));
const snowMaterial = new THREE.PointsMaterial({
  color: 0xffffff,
  size: 0.12,
  transparent: true,
  opacity: 0.9,
  depthWrite: false,
});
const snow = new THREE.Points(snowGeometry, snowMaterial);
scene.add(snow);

const clock = new THREE.Clock();

function setSelectedPiece(piece) {
  if (selectedPiece?.material) {
    setPieceEmissive(selectedPiece, 0x000000);
  }

  selectedPiece = piece;

  if (selectedPiece?.material) {
    setPieceEmissive(selectedPiece, 0x1e5f8f);
  }
}

function releasePieceFromSlot(piece) {
  if (!piece?.userData?.slot) {
    return;
  }

  const previousSlot = piece.userData.slot;
  previousSlot.userData.filled = false;
  previousSlot.material.opacity = slotEmptyOpacity;
  piece.userData.slot = null;
  piece.userData.placed = false;
}

function movePieceOutsidePyramid(piece) {
  const innerRadius = spacing * (currentLevels + 1.9);
  const outerRadius = innerRadius + spacing * 2.3;
  const minSeparation = spacing * 0.92;

  for (let attempt = 0; attempt < 140; attempt += 1) {
    const angle = Math.random() * Math.PI * 2;
    const radius = innerRadius + Math.random() * (outerRadius - innerRadius);
    const candidate = new THREE.Vector3(
      Math.cos(angle) * radius,
      minPieceY + Math.random() * 1.2,
      Math.sin(angle) * radius
    );

    const tooCloseToOtherPiece = pieceMeshes.some(
      (otherPiece) => otherPiece !== piece && otherPiece.position.distanceTo(candidate) < minSeparation
    );

    if (!tooCloseToOtherPiece) {
      piece.position.copy(candidate);
      return;
    }
  }

  piece.position.set(innerRadius, minPieceY + 0.4, 0);
}

function updateViewMovementAxes() {
  camera.getWorldDirection(cameraForwardOnPlane);
  cameraForwardOnPlane.y = 0;

  if (cameraForwardOnPlane.lengthSq() < 0.000001) {
    cameraForwardOnPlane.set(0, 0, -1);
  } else {
    cameraForwardOnPlane.normalize();
  }

  if (Math.abs(cameraForwardOnPlane.x) >= Math.abs(cameraForwardOnPlane.z)) {
    moveToward.set(Math.sign(cameraForwardOnPlane.x) || 1, 0, 0);
  } else {
    moveToward.set(0, 0, Math.sign(cameraForwardOnPlane.z) || 1);
  }

  moveRight.set(-moveToward.z, 0, moveToward.x);
}

function moveSelectedPiece(direction) {
  if (!selectedPiece) {
    return false;
  }

  updateViewMovementAxes();

  let moved = false;

  if (direction === "toward") {
    selectedPiece.position.addScaledVector(moveToward, -keyMoveStep);
    moved = true;
  } else if (direction === "away") {
    selectedPiece.position.addScaledVector(moveToward, keyMoveStep);
    moved = true;
  } else if (direction === "left") {
    selectedPiece.position.addScaledVector(moveRight, -keyMoveStep);
    moved = true;
  } else if (direction === "right") {
    selectedPiece.position.addScaledVector(moveRight, keyMoveStep);
    moved = true;
  } else if (direction === "up") {
    selectedPiece.position.y += verticalMoveStep;
    moved = true;
  } else if (direction === "down") {
    selectedPiece.position.y -= verticalMoveStep;
    moved = true;
  }

  if (!moved) {
    return false;
  }

  releasePieceFromSlot(selectedPiece);
  selectedPiece.position.y = Math.max(selectedPiece.position.y, minPieceY);
  trySnapPiece(selectedPiece);
  return true;
}

function trySnapPiece(piece) {
  if (!piece || piece.userData.placed) {
    return false;
  }

  let nearestSlot = null;
  let nearestDistance = Number.POSITIVE_INFINITY;

  for (const slot of slotMeshes) {
    if (slot.userData.filled) {
      continue;
    }

    const distance = piece.position.distanceTo(slot.position);
    if (distance < nearestDistance) {
      nearestDistance = distance;
      nearestSlot = slot;
    }
  }

  if (nearestSlot && nearestDistance <= snapDistance) {
    placePieceInSlot(piece, nearestSlot);

    checkWin();
    return true;
  }

  return false;
}

function clearGameObjects() {
  // Only slot and piece materials are created per-cube; dispose those. Cube
  // geometry, the block texture, and the cached floor-label geometry/materials
  // are shared across rebuilds, so they must survive a clear.
  for (const group of [pyramidGroup, piecesGroup]) {
    while (group.children.length > 0) {
      const child = group.children.pop();
      if (Array.isArray(child.material)) {
        child.material.forEach((material) => material?.dispose?.());
      } else {
        child.material?.dispose?.();
      }
    }
  }

  pieceMeshes.length = 0;
  slotMeshes.length = 0;
  selectedPiece = null;
}

function buildPyramid(levels) {
  clearGameObjects();
  currentLevels = levels;

  // Shadows are the dominant per-frame cost and it scales with cube count
  // (~levels^3). Keep them for smaller pyramids where they read well, and skip
  // the shadow pass entirely on the largest ones where it hurts most.
  const shadowsEnabled = levels <= 7;
  renderer.shadowMap.enabled = shadowsEnabled;
  dirLight.castShadow = shadowsEnabled;
  if (shadowsEnabled) {
    const shadowExtent = spacing * (levels + 3.5);
    dirLight.shadow.camera.left = -shadowExtent;
    dirLight.shadow.camera.right = shadowExtent;
    dirLight.shadow.camera.top = shadowExtent;
    dirLight.shadow.camera.bottom = -shadowExtent;
    dirLight.shadow.camera.updateProjectionMatrix();
  }

  const slotMaterial = new THREE.MeshStandardMaterial({
    color: 0x96bfe0,
    transparent: true,
    opacity: slotEmptyOpacity,
    roughness: 0.6,
    metalness: 0.1,
    depthWrite: false,
  });

  let slotId = 0;

  for (let y = 0; y < levels; y += 1) {
    const width = levels - y;
    const offset = (width - 1) / 2;

    for (let x = 0; x < width; x += 1) {
      for (let z = 0; z < width; z += 1) {
        const targetPos = new THREE.Vector3(
          (x - offset) * spacing,
          y * spacing,
          (z - offset) * spacing
        );

        const slot = new THREE.Mesh(sharedCubeGeometry, slotMaterial.clone());
        slot.position.copy(targetPos);
        slot.renderOrder = 0;
        slot.userData.floor = y + 1;
        slot.userData.filled = false;
        pyramidGroup.add(slot);
        slotMeshes.push(slot);

        const piece = new THREE.Mesh(
          sharedCubeGeometry,
          new THREE.MeshStandardMaterial({
            map: blockTexture,
            color: 0xffffff,
            roughness: 0.35,
            metalness: 0.12,
          })
        );

        const scatterRadius = spacing * (levels + 1.8);
        const angle = (slotId / Math.max(1, (levels * levels * levels) / 3)) * Math.PI * 2;
        const radialJitter = (Math.random() - 0.5) * spacing * 2.2;
        piece.position.set(
          Math.cos(angle) * (scatterRadius + radialJitter),
          Math.random() * 1.2 + 0.4,
          Math.sin(angle) * (scatterRadius + radialJitter)
        );

        piece.castShadow = shadowsEnabled;
        piece.receiveShadow = false;
        piece.add(createFloorLabelMesh(y + 1));
        piece.userData = {
          placed: false,
          requiredFloor: y + 1,
          slot: null,
        };

        piecesGroup.add(piece);
        pieceMeshes.push(piece);
        slotId += 1;
      }
    }
  }

  const top = levels * spacing;
  orbitControls.target.set(0, top * 0.45, 0);

  const distance = Math.max(8, levels * 3.3);
  camera.position.set(distance * 0.75, distance * 0.75, distance);

  orbitControls.update();
}

function placePieceInSlot(piece, slot) {
  piece.position.copy(slot.position);
  piece.userData.placed = true;
  piece.userData.slot = slot;
  setPieceSurfaceProps(piece, 0.25, 0.2);
  setPieceEmissive(piece, selectedPiece === piece ? 0x1e5f8f : 0x000000);
  slot.userData.filled = true;
  slot.material.opacity = slotFilledOpacity;
}

function formatCountdown(msRemaining) {
  const totalSeconds = Math.max(0, Math.ceil(msRemaining / 1000));
  const minutes = Math.floor(totalSeconds / 60)
    .toString()
    .padStart(2, "0");
  const seconds = (totalSeconds % 60).toString().padStart(2, "0");
  return `${minutes}:${seconds}`;
}

function updateTimerDisplay() {
  if (!timerValue) {
    return;
  }

  if (gameFinished) {
    timerValue.textContent = "Done";
    return;
  }

  const remaining = Math.max(0, gameDeadlineMs - Date.now());
  timerValue.textContent = formatCountdown(remaining);
}

function clearGameTimer() {
  if (gameTimerId !== null) {
    clearTimeout(gameTimerId);
    gameTimerId = null;
  }

  if (countdownIntervalId !== null) {
    clearInterval(countdownIntervalId);
    countdownIntervalId = null;
  }
}

function startGameTimer() {
  clearGameTimer();

  const blockCount = pieceMeshes.length;
  const timeoutSeconds = blockCount * 5;
  const activeRunId = gameRunId;
  gameStartMs = Date.now();
  gameDeadlineMs = Date.now() + timeoutSeconds * 1000;

  updateTimerDisplay();
  countdownIntervalId = setInterval(updateTimerDisplay, 200);

  gameTimerId = setTimeout(() => {
    if (gameFinished || activeRunId !== gameRunId) {
      return;
    }

    clearGameTimer();
    updateTimerDisplay();

    alert(`Time up! You had ${timeoutSeconds} seconds. Starting a new game.`);
    startGame();
  }, timeoutSeconds * 1000);
}

async function createResultSignature(level, elapsedMs) {
  const encoder = new TextEncoder();
  const keyData = encoder.encode(RESULT_SIGNING_KEY);
  const payload = encoder.encode(`${level}:${elapsedMs}`);
  const cryptoKey = await crypto.subtle.importKey(
    "raw",
    keyData,
    { name: "HMAC", hash: "SHA-256" },
    false,
    ["sign"]
  );
  const signatureBuffer = await crypto.subtle.sign("HMAC", cryptoKey, payload);
  return Array.from(new Uint8Array(signatureBuffer), (byte) => byte.toString(16).padStart(2, "0")).join("");
}

async function postLevelResult(level, elapsedMs) {
  const signature = await createResultSignature(level, elapsedMs);
  const response = await fetch("/api/level-result", {
    method: "POST",
    headers: {
      "Content-Type": "application/json",
    },
    body: JSON.stringify({
      level,
      elapsedMs,
      signature,
    }),
  });

  const data = await response.json().catch(() => ({}));

  if (!response.ok) {
    throw new Error(data.message || "Failed to submit result");
  }

  return typeof data.message === "string" ? data.message : "success";
}

function checkWin() {
  if (gameFinished) {
    return;
  }

  const isComplete = pieceMeshes.every(
    (piece) => piece.userData.slot && piece.userData.slot.userData.floor === piece.userData.requiredFloor
  );
  if (isComplete) {
    gameFinished = true;
    clearGameTimer();
    updateTimerDisplay();
    setTimeout(() => {
      const elapsedMs = Math.max(0, Date.now() - gameStartMs);
      postLevelResult(currentLevels, elapsedMs)
        .then((message) => {
          alert(message);
        })
        .catch((error) => {
          alert(error.message || "Failed to submit result");
        });
    }, 50);
  }
}

function autoBuildCurrentPyramid() {
  for (const piece of pieceMeshes) {
    releasePieceFromSlot(piece);
  }

  const piecesByFloor = [...pieceMeshes].sort((left, right) => left.userData.requiredFloor - right.userData.requiredFloor);

  for (const piece of piecesByFloor) {
    const targetSlot = slotMeshes.find(
      (slot) => !slot.userData.filled && slot.userData.floor === piece.userData.requiredFloor
    );

    if (!targetSlot) {
      continue;
    }

    placePieceInSlot(piece, targetSlot);
  }

  checkWin();
}

function runSpeedrun(levels) {
  const parsedLevels = Number.parseInt(levels, 10);
  const safeLevels = Math.min(9, Math.max(2, Number.isFinite(parsedLevels) ? parsedLevels : 4));
  levelsInput.value = String(safeLevels);
  startGame();
  requestAnimationFrame(() => {
    autoBuildCurrentPyramid();
  });
}

function startGame() {
  gameRunId += 1;
  gameFinished = false;

  const rawLevels = Number.parseInt(levelsInput.value, 10);
  const levels = Math.min(9, Math.max(2, Number.isFinite(rawLevels) ? rawLevels : 4));
  levelsInput.value = String(levels);
  buildPyramid(levels);
  startGameTimer();
}

startBtn.addEventListener("click", startGame);

window.addEventListener("pyramid-speedrun", (event) => {
  runSpeedrun(event?.detail?.levels);
});

for (const button of keypadButtons) {
  button.addEventListener("pointerdown", (event) => {
    event.preventDefault();
    const direction = button.dataset.move;
    moveSelectedPiece(direction);
  });
}

renderer.domElement.addEventListener("pointerdown", (event) => {
  const rect = renderer.domElement.getBoundingClientRect();
  pointer.x = ((event.clientX - rect.left) / rect.width) * 2 - 1;
  pointer.y = -((event.clientY - rect.top) / rect.height) * 2 + 1;

  raycaster.setFromCamera(pointer, camera);
  const intersects = raycaster.intersectObjects(pieceMeshes, false);

  const candidate = intersects[0]?.object;
  if (candidate) {
    setSelectedPiece(candidate);
  }
});

window.addEventListener("keydown", (event) => {
  if (!selectedPiece) {
    return;
  }

  const lowerKey = event.key.toLowerCase();

  if (lowerKey === "r") {
    releasePieceFromSlot(selectedPiece);
    movePieceOutsidePyramid(selectedPiece);
    event.preventDefault();
    return;
  }

  let moved = false;

  if (event.key === "ArrowUp") {
    moved = moveSelectedPiece("away");
  } else if (event.key === "ArrowDown") {
    moved = moveSelectedPiece("toward");
  } else if (event.key === "ArrowLeft") {
    moved = moveSelectedPiece("left");
  } else if (event.key === "ArrowRight") {
    moved = moveSelectedPiece("right");
  } else if (lowerKey === "u") {
    moved = moveSelectedPiece("up");
  } else if (lowerKey === "d") {
    moved = moveSelectedPiece("down");
  }

  if (moved) {
    event.preventDefault();
  }
});

window.addEventListener("resize", () => {
  camera.aspect = window.innerWidth / window.innerHeight;
  camera.updateProjectionMatrix();
  renderer.setSize(window.innerWidth, window.innerHeight);
});

function animate() {
  requestAnimationFrame(animate);
  const delta = clock.getDelta();
  const elapsed = clock.elapsedTime;

  const targetOpacity = camera.position.y < groundY ? 1 : 0;
  const fadeStep = delta / undersideFadeDuration;
  undersideMaterial.opacity = THREE.MathUtils.damp(
    undersideMaterial.opacity,
    targetOpacity,
    10,
    delta
  );

  if (Math.abs(targetOpacity - undersideMaterial.opacity) < fadeStep) {
    undersideMaterial.opacity = targetOpacity;
  }

  const snowPositionAttr = snowGeometry.getAttribute("position");
  const snowArray = snowPositionAttr.array;

  for (let i = 0; i < snowCount; i += 1) {
    const index = i * 3;
    snowArray[index + 1] -= snowSpeeds[i] * delta;
    snowArray[index] += Math.sin(elapsed * 0.9 + i * 0.21) * snowDrift[i] * delta;
    snowArray[index + 2] += Math.cos(elapsed * 0.7 + i * 0.17) * snowDrift[i] * delta;

    if (snowArray[index + 1] < snowBottomY) {
      snowArray[index] = (Math.random() - 0.5) * snowArea;
      snowArray[index + 1] = snowTopY + Math.random() * 7;
      snowArray[index + 2] = (Math.random() - 0.5) * snowArea;
    }
  }

  snowPositionAttr.needsUpdate = true;
  orbitControls.update();
  renderer.render(scene, camera);
}

startGame();
animate();
