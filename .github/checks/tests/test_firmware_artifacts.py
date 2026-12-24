from __future__ import annotations

import json
import subprocess
import tempfile
import unittest
from pathlib import Path

import verify_firmware_artifacts as firmware_artifacts


def write_file(root: Path, relative_path: str, content: str = "") -> Path:
    path = root / relative_path
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(content, encoding="utf-8")
    return path


def write_bytes(root: Path, relative_path: str, content: bytes) -> Path:
    path = root / relative_path
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(content)
    return path


class FirmwareArtifactTests(unittest.TestCase):
    artifact_path = "firmware/factory.bin"

    def setUp(self) -> None:
        self.temp_dir = tempfile.TemporaryDirectory()
        self.repo = Path(self.temp_dir.name)
        subprocess.run(["git", "init", "-q", str(self.repo)], check=True)

    def tearDown(self) -> None:
        self.temp_dir.cleanup()

    def manifest(self, artifacts: list[dict[str, object]] | None = None) -> Path:
        data = b"factory-image"
        write_bytes(self.repo, self.artifact_path, data)
        artifact = {
            "path": self.artifact_path,
            "kind": "firmware",
            "sha256": firmware_artifacts.sha256_file(self.repo / self.artifact_path),
            "size": len(data),
        }
        manifest = write_file(
            self.repo,
            "firmware/artifacts.json",
            json.dumps({"version": 1, "artifacts": artifacts if artifacts is not None else [artifact]}),
        )
        subprocess.run(["git", "-C", str(self.repo), "add", "-A"], check=True)
        return manifest

    def test_verify_passes_for_a_checked_in_artifact(self) -> None:
        firmware_artifacts.verify(self.repo, self.manifest())

    def test_verify_rejects_hash_and_size_mismatches(self) -> None:
        manifest = self.manifest()
        write_bytes(self.repo, self.artifact_path, b"changed-image")
        with self.assertRaisesRegex(firmware_artifacts.VerificationError, "SHA-256 mismatch"):
            firmware_artifacts.verify(self.repo, manifest)
        write_bytes(self.repo, self.artifact_path, b"changed")
        with self.assertRaisesRegex(firmware_artifacts.VerificationError, "size mismatch"):
            firmware_artifacts.verify(self.repo, manifest)

    def test_verify_rejects_invalid_manifest_schema(self) -> None:
        manifest = self.manifest()
        manifest.write_text('{"version": 1, "artifacts": [], "extra": true}', encoding="utf-8")
        with self.assertRaisesRegex(firmware_artifacts.VerificationError, "manifest schema"):
            firmware_artifacts.verify(self.repo, manifest)

    def test_verify_rejects_duplicate_json_keys_and_boolean_version(self) -> None:
        manifest = self.manifest()
        manifest.write_text(
            '{"version": 1, "version": 1, "artifacts": []}',
            encoding="utf-8",
        )
        with self.assertRaisesRegex(
            firmware_artifacts.VerificationError, "duplicate JSON object key"
        ):
            firmware_artifacts.verify(self.repo, manifest)

        manifest.write_text(
            '{"version": true, "artifacts": []}', encoding="utf-8"
        )
        with self.assertRaisesRegex(
            firmware_artifacts.VerificationError, "unsupported manifest version"
        ):
            firmware_artifacts.verify(self.repo, manifest)

    def test_verify_rejects_missing_artifacts(self) -> None:
        manifest = self.manifest()
        (self.repo / self.artifact_path).unlink()
        with self.assertRaisesRegex(firmware_artifacts.VerificationError, "missing artifact"):
            firmware_artifacts.verify(self.repo, manifest)

    def test_verify_rejects_unsafe_and_duplicate_paths(self) -> None:
        unsafe = self.manifest(
            [{"path": "../outside.bin", "kind": "firmware", "sha256": "0" * 64, "size": 0}]
        )
        with self.assertRaisesRegex(firmware_artifacts.VerificationError, "unsafe artifact path"):
            firmware_artifacts.verify(self.repo, unsafe)

        duplicate = self.manifest(
            [
                {"path": self.artifact_path, "kind": "firmware", "sha256": "0" * 64, "size": 0},
                {"path": self.artifact_path, "kind": "firmware", "sha256": "0" * 64, "size": 0},
            ]
        )
        with self.assertRaisesRegex(firmware_artifacts.VerificationError, "duplicate artifact path"):
            firmware_artifacts.verify(self.repo, duplicate)

    def test_verify_rejects_an_unlisted_checked_in_binary(self) -> None:
        manifest = self.manifest()
        write_bytes(self.repo, "firmware/unlisted.bin", b"unlisted")
        subprocess.run(["git", "-C", str(self.repo), "add", "firmware/unlisted.bin"], check=True)
        with self.assertRaisesRegex(firmware_artifacts.VerificationError, "unlisted checked-in firmware binary"):
            firmware_artifacts.verify(self.repo, manifest)

    def test_verify_does_not_infer_an_unclassified_checked_in_archive(self) -> None:
        manifest = self.manifest()
        write_bytes(self.repo, "firmware/unlisted.zip", b"unlisted")
        subprocess.run(["git", "-C", str(self.repo), "add", "firmware/unlisted.zip"], check=True)
        firmware_artifacts.verify(self.repo, manifest)

    def test_verify_passes_for_a_listed_delivery_archive(self) -> None:
        archive_path = "firmware/delivery.zip"
        data = b"delivery-archive"
        archive = write_bytes(self.repo, archive_path, data)
        manifest = write_file(
            self.repo,
            "firmware/artifacts.json",
            json.dumps(
                {
                    "version": 1,
                    "artifacts": [{
                        "path": archive_path,
                        "kind": "delivery_archive",
                        "sha256": firmware_artifacts.sha256_file(archive),
                        "size": len(data),
                    }],
                }
            ),
        )
        subprocess.run(["git", "-C", str(self.repo), "add", "-A"], check=True)
        firmware_artifacts.verify(self.repo, manifest)

    def test_verify_rejects_a_listed_symlink_artifact(self) -> None:
        manifest = self.manifest()
        artifact = self.repo / self.artifact_path
        target = write_bytes(self.repo, "firmware/target.dat", artifact.read_bytes())
        artifact.unlink()
        try:
            artifact.symlink_to(target.name)
        except (NotImplementedError, OSError) as error:
            self.skipTest(f"symlinks are unavailable: {error}")
        subprocess.run(["git", "-C", str(self.repo), "add", "-A"], check=True)
        with self.assertRaisesRegex(firmware_artifacts.VerificationError, "artifact must not be a symlink"):
            firmware_artifacts.verify(self.repo, manifest)
        with self.assertRaisesRegex(firmware_artifacts.VerificationError, "artifact must not be a symlink"):
            firmware_artifacts.verify(self.repo, manifest, index=True)

    def test_index_verification_uses_staged_blobs(self) -> None:
        manifest = self.manifest()
        write_bytes(self.repo, self.artifact_path, b"changed-after-staging")
        with self.assertRaisesRegex(
            firmware_artifacts.VerificationError, "size mismatch"
        ):
            firmware_artifacts.verify(self.repo, manifest)
        firmware_artifacts.verify(self.repo, manifest, index=True)

    def test_untracked_manifest_is_allowed_only_in_worktree_mode(self) -> None:
        manifest = self.manifest()
        subprocess.run(
            [
                "git",
                "-C",
                str(self.repo),
                "rm",
                "--cached",
                "firmware/artifacts.json",
            ],
            check=True,
            capture_output=True,
        )
        firmware_artifacts.verify(self.repo, manifest)
        with self.assertRaisesRegex(
            firmware_artifacts.VerificationError, "manifest is not checked in"
        ):
            firmware_artifacts.verify(self.repo, manifest, index=True)


class BoardRecoveryTests(unittest.TestCase):
    def test_each_model_maps_to_its_own_checked_image(self) -> None:
        root = Path(__file__).resolve().parents[3]
        firmware = root / "firmware"
        products = json.loads((firmware / "manifest.json").read_text())["products"]
        artifacts = firmware_artifacts.read_manifest((firmware / "artifacts.json").read_bytes())
        images = {item["path"] for item in artifacts if item["kind"] == "firmware"}
        self.assertCountEqual(
            [product["model"] for product in products],
            ["ESP32-S3-Touch-LCD-4", "ESP32-S3-LCD-4"],
        )
        for product in products:
            self.assertEqual(product["id"], product["model"].lower())
            self.assertTrue(product["files"])
            for image in product["files"]:
                self.assertTrue(image.startswith(f'firmware/{product["model"]}_FactoryOnly_'))
                self.assertIn(image, images)
            for language in ("en", "zh"):
                guide = (root / product["readme"][language]).read_text(encoding="utf-8")
                for image in product["files"]:
                    self.assertIn(Path(image).name, guide)
