/* FRE 7831 Teaching Workspace — Reusable Exam Practice Components */
(function () {
  "use strict";

  /* 1. True/False Crystallized-Knowledge Gauntlet
   * Usage: <div class="widget-box" data-tf-gauntlet>
   *          <div class="tf-item" data-answer="false" data-explain="..." data-cite="Part 4, Slide 9">
   *            <div class="tf-statement">...</div>
   *          </div>
   *        </div>
   */
  function initTrueFalseGauntlet() {
    document.querySelectorAll("[data-tf-gauntlet]").forEach(function (box) {
      var items = Array.prototype.slice.call(box.querySelectorAll(".tf-item"));
      if (!items.length) return;

      var header = document.createElement("div");
      header.className = "widget-header";
      var titleText = box.getAttribute("data-title") || "True / False Crystallized-Knowledge Gauntlet";
      header.innerHTML =
        '<span class="widget-title">' + titleText + "</span>" +
        '<div style="display:flex;gap:0.5rem;align-items:center;">' +
        '  <span class="score-pill" data-score>0 / ' + items.length + " correct</span>" +
        '  <button type="button" class="btn" data-filter-missed>Drill Missed</button>' +
        '  <button type="button" class="btn" data-reset>Reset</button>' +
        "</div>";
      box.insertBefore(header, box.firstChild);

      var scoreEl = header.querySelector("[data-score]");
      var state = items.map(function () { return null; }); // null | true | false (whether answered accurately)

      function updateScore() {
        var answered = state.filter(function (s) { return s !== null; }).length;
        var right = state.filter(function (s) { return s === true; }).length;
        scoreEl.textContent = right + " / " + items.length + " correct (" + answered + " answered)";
      }

      items.forEach(function (item, idx) {
        var stmtEl = item.querySelector(".tf-statement");
        var stmtHtml = stmtEl ? stmtEl.innerHTML : item.innerHTML;
        var expected = (item.getAttribute("data-answer") || "").toLowerCase() === "true";
        var explain = item.getAttribute("data-explain") || "";
        var cite = item.getAttribute("data-cite") || "";

        item.innerHTML =
          '<div class="tf-row">' +
          '  <div class="tf-statement"><strong>#' + (idx + 1) + ".</strong> " + stmtHtml + "</div>" +
          '  <div class="tf-actions">' +
          '    <button type="button" class="btn tf-btn" data-pick="true">True</button>' +
          '    <button type="button" class="btn tf-btn" data-pick="false">False</button>' +
          "  </div>" +
          "</div>" +
          '<div class="tf-feedback"></div>';

        var btns = item.querySelectorAll("[data-pick]");
        var fb = item.querySelector(".tf-feedback");

        btns.forEach(function (btn) {
          btn.addEventListener("click", function () {
            var picked = btn.getAttribute("data-pick") === "true";
            var ok = picked === expected;
            state[idx] = ok;

            item.classList.remove("correct", "wrong");
            item.classList.add(ok ? "correct" : "wrong");
            btns.forEach(function (b) {
              b.classList.remove("selected-ok", "selected-err");
            });
            btn.classList.add(ok ? "selected-ok" : "selected-err");

            fb.innerHTML =
              "<strong>" + (ok ? "Correct." : "Trap caught!") + "</strong> " +
              "Answer is <strong>" + (expected ? "TRUE" : "FALSE") + "</strong>. " +
              explain +
              (cite ? ' <span class="citation">' + cite + "</span>" : "");
            fb.classList.add("visible");
            updateScore();
          });
        });
      });

      header.querySelector("[data-filter-missed]").addEventListener("click", function () {
        var anyMissed = state.some(function (s) { return s === false; });
        if (!anyMissed) {
          items.forEach(function (it) { it.style.display = ""; });
          return;
        }
        items.forEach(function (it, idx) {
          if (state[idx] === true) {
            it.style.display = "none";
          } else {
            it.style.display = "";
            it.classList.remove("correct", "wrong");
            it.querySelector(".tf-feedback").classList.remove("visible");
            it.querySelectorAll("[data-pick]").forEach(function (b) {
              b.classList.remove("selected-ok", "selected-err");
            });
            state[idx] = null;
          }
        });
        updateScore();
      });

      header.querySelector("[data-reset]").addEventListener("click", function () {
        items.forEach(function (it, idx) {
          it.style.display = "";
          it.classList.remove("correct", "wrong");
          it.querySelector(".tf-feedback").classList.remove("visible");
          it.querySelectorAll("[data-pick]").forEach(function (b) {
            b.classList.remove("selected-ok", "selected-err");
          });
          state[idx] = null;
        });
        updateScore();
      });
    });
  }

  /* 2. Equal-Length Multiple-Choice Widget
   * Validates option word counts in console to enforce /teach anti-clue rule.
   */
  function initEqualMcq() {
    document.querySelectorAll("[data-mcq]").forEach(function (box) {
      var opts = Array.prototype.slice.call(box.querySelectorAll(".mcq-option"));
      var fb = box.querySelector(".tf-feedback");
      if (!opts.length) return;

      var wordCounts = opts.map(function (o) {
        return o.textContent.trim().split(/\s+/).length;
      });
      var firstCount = wordCounts[0];
      if (wordCounts.some(function (c) { return c !== firstCount; })) {
        console.warn("MCQ word-count mismatch detected:", wordCounts, box);
      }

      opts.forEach(function (opt) {
        opt.addEventListener("click", function () {
          var isRight = opt.getAttribute("data-correct") === "true";
          opts.forEach(function (o) {
            o.classList.remove("correct", "wrong");
          });
          opt.classList.add(isRight ? "correct" : "wrong");
          if (fb) {
            var msg = opt.getAttribute("data-explain") || box.getAttribute("data-explain") || "";
            fb.innerHTML =
              "<strong>" + (isRight ? "Spot on." : "Not quite — try retrieving the exact rule.") + "</strong> " + msg;
            fb.classList.add("visible");
          }
        });
      });
    });
  }

  /* 3. Bug Hunter Widget (Modeled on FRE 7831 Sample Final Q10:
   *    "Circle the errors... if you mistakenly mark correct codes as errors, it will be counted as your mistake.")
   */
  function initBugHunter() {
    document.querySelectorAll("[data-bug-hunter]").forEach(function (box) {
      var lines = Array.prototype.slice.call(box.querySelectorAll(".bug-line"));
      var gradeBtn = box.querySelector("[data-grade-bugs]");
      var resetBtn = box.querySelector("[data-reset-bugs]");
      var resultEl = box.querySelector("[data-bug-result]");

      lines.forEach(function (line, i) {
        var codeText = line.textContent;
        line.innerHTML =
          '<span class="line-no">' + (i + 1) + "</span>" +
          '<span class="line-code"></span>' +
          '<span class="line-badge"></span>';
        line.querySelector(".line-code").textContent = codeText;

        line.addEventListener("click", function () {
          if (box.classList.contains("graded")) return;
          line.classList.toggle("flagged");
          var badge = line.querySelector(".line-badge");
          badge.textContent = line.classList.contains("flagged") ? "CIRCLED ERROR" : "";
        });
      });

      if (gradeBtn) {
        gradeBtn.addEventListener("click", function () {
          box.classList.add("graded");
          var hits = 0, misses = 0, falsePositives = 0, totalBugs = 0;
          var details = [];

          lines.forEach(function (line, i) {
            var isBug = line.getAttribute("data-bug") === "true";
            var fix = line.getAttribute("data-fix") || "";
            var flagged = line.classList.contains("flagged");
            var badge = line.querySelector(".line-badge");

            if (isBug) totalBugs++;

            if (isBug && flagged) {
              hits++;
              line.classList.add("graded-hit");
              badge.textContent = "CAUGHT BUG";
              details.push("<li><strong>Line " + (i + 1) + " (Caught):</strong> " + fix + "</li>");
            } else if (isBug && !flagged) {
              misses++;
              line.classList.add("graded-miss");
              badge.textContent = "MISSED BUG";
              details.push("<li><strong>Line " + (i + 1) + " (Missed):</strong> " + fix + "</li>");
            } else if (!isBug && flagged) {
              falsePositives++;
              line.classList.add("graded-fp");
              badge.textContent = "FALSE POSITIVE (-1)";
              details.push("<li><strong>Line " + (i + 1) + " (Penalty!):</strong> Valid code marked as error. " + fix + "</li>");
            }
          });

          var netScore = Math.max(0, hits - falsePositives);
          if (resultEl) {
            resultEl.innerHTML =
              "<p><strong>Exam Score: " + netScore + " / " + totalBugs + "</strong> " +
              "(Caught: " + hits + ", Missed: " + misses + ", False-Positive Penalties: -" + falsePositives + ")</p>" +
              "<ul>" + details.join("") + "</ul>";
            resultEl.classList.add("visible");
          }
        });
      }

      if (resetBtn) {
        resetBtn.addEventListener("click", function () {
          box.classList.remove("graded");
          lines.forEach(function (line) {
            line.classList.remove("flagged", "graded-hit", "graded-miss", "graded-fp");
            line.querySelector(".line-badge").textContent = "";
          });
          if (resultEl) {
            resultEl.classList.remove("visible");
            resultEl.innerHTML = "";
          }
        });
      }
    });
  }

  /* 4. Closed-Book Handwritten Recall & Rubric Self-Check */
  function initRecallPrompt() {
    document.querySelectorAll("[data-recall]").forEach(function (box) {
      var btn = box.querySelector("[data-reveal-btn]");
      var sol = box.querySelector(".solution-reveal");
      if (btn && sol) {
        btn.addEventListener("click", function () {
          sol.classList.toggle("visible");
          btn.textContent = sol.classList.contains("visible") ? "Hide Canonical Solution" : "Check Against Canonical Solution";
        });
      }
    });
  }

  /* 5. Multi-Scenario Pipeline Stepper (MapReduce 6-Phase / Workflow Simulator) */
  function initPipelineStepper() {
    document.querySelectorAll("[data-pipeline-stepper]").forEach(function (box) {
      var scenarioBtns = Array.prototype.slice.call(box.querySelectorAll("[data-scenario-btn]"));
      var panels = Array.prototype.slice.call(box.querySelectorAll("[data-scenario-panel]"));

      function wirePanel(panel) {
        var stepBtns = Array.prototype.slice.call(panel.querySelectorAll("[data-step-btn]"));
        var cards = Array.prototype.slice.call(panel.querySelectorAll("[data-step-card]"));
        var prevBtn = panel.querySelector("[data-step-prev]");
        var nextBtn = panel.querySelector("[data-step-next]");
        var statusEl = panel.querySelector("[data-step-status]");
        var idx = 0;

        function render(newIdx) {
          if (!cards.length) return;
          idx = Math.max(0, Math.min(cards.length - 1, newIdx));
          stepBtns.forEach(function (b, i) { b.classList.toggle("active", i === idx); });
          cards.forEach(function (c, i) { c.classList.toggle("visible", i === idx); });
          if (prevBtn) prevBtn.disabled = idx === 0;
          if (nextBtn) nextBtn.disabled = idx === cards.length - 1;
          if (statusEl) statusEl.textContent = "Phase " + (idx + 1) + " of " + cards.length;
        }

        stepBtns.forEach(function (btn, i) {
          btn.addEventListener("click", function () { render(i); });
        });
        if (prevBtn) prevBtn.addEventListener("click", function () { render(idx - 1); });
        if (nextBtn) nextBtn.addEventListener("click", function () { render(idx + 1); });
        render(0);
      }

      panels.forEach(wirePanel);

      scenarioBtns.forEach(function (btn) {
        btn.addEventListener("click", function () {
          var target = btn.getAttribute("data-scenario-btn");
          scenarioBtns.forEach(function (b) { b.classList.toggle("active", b === btn); });
          panels.forEach(function (p) {
            p.style.display = p.getAttribute("data-scenario-panel") === target ? "" : "none";
          });
        });
      });
    });
  }

  document.addEventListener("DOMContentLoaded", function () {
    initTrueFalseGauntlet();
    initEqualMcq();
    initBugHunter();
    initRecallPrompt();
    initPipelineStepper();
  });
})();
